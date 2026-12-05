#include "UpdateService.h"

#include <iomanip>
#include <iostream>
#include <regex>
#include <sstream>

namespace HaloCEGametypeEditor {

namespace {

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

    curl_easy_setopt(curl, CURLOPT_URL, "https://api.github.com/repos/nocti1/HaloCE-Gametype-Editor/releases/latest");
    curl_easy_setopt(curl, CURLOPT_USERAGENT, userAgent.c_str());
    ApplyCommonOptions(curl); // certificate + host verification stay ON (libcurl defaults)
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    if (debug) {
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
    }

    CURLcode status = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    if (status != CURLE_OK) {
        result.error = curl_easy_strerror(status);
        std::cout << "curl_easy_perform() failed: " << result.error << std::endl;
        return result;
    }

    std::cout << "Curl finished: received " << response.size() << " bytes." << std::endl;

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

        std::cout << "Latest version: " << tagName << std::endl;
    }
    catch (const std::exception& ex) {
        result.error = ex.what();
        std::cerr << "Unable to parse the GitHub release response: " << result.error << std::endl;
    }

    return result;
}

std::string UpdateService::FetchDetailsPage(int index) {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    CURL* curl = curl_easy_init();
    std::string responseData;

    if (curl != nullptr) {
        const std::string page = (index == 1337) ? "_" : std::to_string(index);
        const std::string url =
            "https://raw.githubusercontent.com/nocti1/HaloCE-Gametype-Editor/master/details/details_" + page + ".html";

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        ApplyCommonOptions(curl);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseData);

        CURLcode status = curl_easy_perform(curl);
        if (status != CURLE_OK) {
            std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(status) << std::endl;
            responseData.clear(); // never hand back a partial or error page
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return responseData;
}

std::string UpdateService::FetchStyleSheet() {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    CURL* curl = curl_easy_init();
    std::string responseData;

    if (curl != nullptr) {
        curl_easy_setopt(curl, CURLOPT_URL, "https://raw.githubusercontent.com/nocti1/HaloCE-Gametype-Editor/master/details/style.css");
        ApplyCommonOptions(curl);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseData);

        CURLcode status = curl_easy_perform(curl);
        if (status != CURLE_OK) {
            std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(status) << std::endl;
            responseData.clear();
        }

        curl_easy_cleanup(curl);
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
