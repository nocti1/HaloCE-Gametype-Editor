#pragma once

#include "SysIncludes.h"
#include "DetailsPages.h"

#include <string>

namespace HaloCEGametypeEditor {

    // Network-facing update and documentation requests. The UI supplies its
    // current version and renders whatever this class returns.
    class UpdateService
    {
    public:
        struct CheckResult
        {
            bool succeeded = false;
            bool updateAvailable = false;
            std::string latestVersion;
            std::string error;
        };

        // currentVersion is the application's own version, e.g. "1.0.1".
        static CheckResult Check(const std::string& currentVersion, bool debug);
        // <0 if a is older than b, 0 if equal, >0 if newer. Compares dotted numbers ("1.10" > "1.9").
        static int CompareVersions(const std::string& a, const std::string& b);
        static std::string FetchDetailsPage(int index);
        static std::string FetchStyleSheet();

    private:
        static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* output);
        static void ApplyCommonOptions(CURL* curl);
    };
}
