#include "UpdateService.h"
#include "DebugLog.h"

#include <iomanip>
#include <regex>
#include <sstream>

namespace HaloCEGametypeEditor {

namespace {

    // Writes one line to the debug console for a finished request: what was asked
    // for, the HTTP status, the size of the reply and how long it took.
    void LogRequest(CURL* curl, const char* description, const std::string& url, CURLcode status, std::size_t bytes) {
        long httpStatus = 0;
        double seconds = 0.0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpStatus);
        curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &seconds);
        const long milliseconds = static_cast<long>(seconds * 1000.0 + 0.5);

        if (status == CURLE_OK) {
            DebugLog::Info("Network") << "Downloaded " << description << ": HTTP " << httpStatus << ", " << bytes << " bytes in " << milliseconds << " ms (" << url << ")";
        }
        else if (httpStatus != 0) {
            DebugLog::Error("Network") << "Unable to download " << description << ": HTTP " << httpStatus << " after " << milliseconds << " ms (" << url << ")";
        }
        else {
            // No reply from the server at all: no connection, a timeout, a certificate problem, and so on.
            DebugLog::Error("Network") << "Unable to download " << description << ": " << curl_easy_strerror(status) << " after " << milliseconds << " ms (" << url << ")";
        }
    }

    // libcurl's own account of a request (connection, certificate and headers),
    // sent to the debug console in place of stderr. "*" is a note from libcurl,
    // ">" a header that was sent and "<" a header that was received.
    int CurlDebugCallback(CURL*, curl_infotype type, char* data, size_t size, void*) {
        const char* prefix = nullptr;
        switch (type) {
        case CURLINFO_TEXT:       prefix = "* "; break;
        case CURLINFO_HEADER_OUT: prefix = "> "; break;
        case CURLINFO_HEADER_IN:  prefix = "< "; break;
        default: return 0; // the data itself is not shown
        }

        const std::string text(data, size);
        std::size_t start = 0;
        while (start < text.size()) {
            std::size_t end = text.find('\n', start);
            if (end == std::string::npos) {
                end = text.size();
            }
            std::string line = text.substr(start, end - start);
            while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
                line.pop_back();
            }
            if (!line.empty()) {
                DebugLog::Debug("Network") << prefix << line;
            }
            start = end + 1;
        }
        return 0;
    }

    // Extracts the first dotted number run ("v1.0.1-beta" -> {1,0,1}).
    std::vector<unsigned long> ParseVersionParts(const std::string& text) {
        std::vector<unsigned long> parts;
        const std::regex versionRegex("[0-9]+(\\.[0-9]+)*");
        std::smatch match;
        if (!std::regex_search(text, match, versionRegex)) {
            return parts;
        }

        std::stringstream stream(match.str());
        std::string piece;
        while (std::getline(stream, piece, '.')) {
            if (piece.size() > 9) {
                piece = "999999999"; // avoid overflow on absurd input
            }
            parts.push_back(std::stoul(piece));
        }
        return parts;
    }

}

int UpdateService::CompareVersions(const std::string& a, const std::string& b) {
    std::vector<unsigned long> left = ParseVersionParts(a);
    std::vector<unsigned long> right = ParseVersionParts(b);
    const size_t count = (left.size() > right.size()) ? left.size() : right.size();
    left.resize(count, 0);
    right.resize(count, 0);

    for (size_t i = 0; i < count; ++i) {
        if (left[i] < right[i]) return -1;
        if (left[i] > right[i]) return 1;
    }
    return 0;
}

UpdateService::CheckResult UpdateService::Check(const std::string& currentVersion, bool debug) {
    CheckResult result;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    CURL* curl = curl_easy_init();

    if (curl == nullptr) {
        result.error = "Failed to initialize libcurl.";
        curl_global_cleanup();
        return result;
    }

    std::string response;
    const std::string userAgent = "HaloCE Gametype Editor/" + currentVersion;
    const std::string url = "https://api.github.com/repos/nocti1/HaloCE-Gametype-Editor/releases/latest";

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_USERAGENT, userAgent.c_str());
    ApplyCommonOptions(curl); // certificate + host verification stay ON (libcurl defaults)
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    if (debug) {
        curl_easy_setopt(curl, CURLOPT_DEBUGFUNCTION, CurlDebugCallback);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
    }

    CURLcode status = curl_easy_perform(curl);
    LogRequest(curl, "the latest release information", url, status, response.size());
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    if (status != CURLE_OK) {
        result.error = curl_easy_strerror(status);
        return result;
    }

    if (response.size() <= 1) {
        result.error = "Empty response from GitHub.";
        return result;
    }

    try {
        nlohmann::json jsonObject = nlohmann::json::parse(response);
        const std::string tagName = jsonObject.at("tag_name").get<std::string>();

        if (ParseVersionParts(tagName).empty()) {
            result.error = "Could not find a version in the latest release tag.";
            return result;
        }

        result.latestVersion = tagName;
        result.succeeded = true;
        result.updateAvailable = CompareVersions(tagName, currentVersion) > 0;
    }
    catch (const std::exception& ex) {
        result.error = std::string("Unable to read GitHub's reply: ") + ex.what();
    }

    return result;
}

std::string UpdateService::FetchDetailsPage(int index) {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    CURL* curl = curl_easy_init();
    std::string responseData;

    if (curl != nullptr) {
        // Page names contain spaces, so they have to be percent-encoded for the URL.
        char* escapedName = curl_easy_escape(curl, DetailsPageName(index), 0);
        const std::string url =
            std::string("https://raw.githubusercontent.com/nocti1/HaloCE-Gametype-Editor/master/HaloCE%20Gametype%20Editor/Details/")
            + (escapedName != nullptr ? escapedName : "") + ".html";
        curl_free(escapedName);

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        ApplyCommonOptions(curl);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseData);

        CURLcode status = curl_easy_perform(curl);
        LogRequest(curl, (std::string("details page \"") + DetailsPageName(index) + "\"").c_str(), url, status, responseData.size());
        if (status != CURLE_OK) {
            responseData.clear(); // never hand back a partial or error page
        }

        curl_easy_cleanup(curl);
    }
    else {
        DebugLog::Error("Network") << "Unable to download details page \"" << DetailsPageName(index) << "\": libcurl could not be started.";
    }

    curl_global_cleanup();
    return responseData;
}

std::string UpdateService::FetchStyleSheet() {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    CURL* curl = curl_easy_init();
    std::string responseData;

    if (curl != nullptr) {
        const std::string url = "https://raw.githubusercontent.com/nocti1/HaloCE-Gametype-Editor/master/HaloCE%20Gametype%20Editor/Details/Style.css";
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        ApplyCommonOptions(curl);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseData);

        CURLcode status = curl_easy_perform(curl);
        LogRequest(curl, "the details style sheet", url, status, responseData.size());
        if (status != CURLE_OK) {
            responseData.clear();
        }

        curl_easy_cleanup(curl);
    }
    else {
        DebugLog::Error("Network") << "Unable to download the details style sheet: libcurl could not be started.";
    }

    curl_global_cleanup();
    return responseData;
}

size_t UpdateService::WriteCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    const size_t totalSize = size * nmemb;
    if (contents != nullptr && output != nullptr && totalSize > 0) {
        output->append(static_cast<const char*>(contents), totalSize);
        return totalSize;
    }
    return 0;
}

void UpdateService::ApplyCommonOptions(CURL* curl) {
    // Schannel: don't fail the request just because the revocation server is unreachable,
    // but still verify the certificate chain and host name.
#ifdef CURLSSLOPT_REVOKE_BEST_EFFORT
    curl_easy_setopt(curl, CURLOPT_SSL_OPTIONS, CURLSSLOPT_REVOKE_BEST_EFFORT); // libcurl >= 7.70
#else
    curl_easy_setopt(curl, CURLOPT_SSL_OPTIONS, CURLSSLOPT_NO_REVOKE);          // older libcurl
#endif
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 20L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 5L);
    curl_easy_setopt(curl, CURLOPT_FAILONERROR, 1L); // HTTP 4xx/5xx counts as a failure
    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
}

}
