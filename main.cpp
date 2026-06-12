/**
 * If not stated otherwise in this file or this component's LICENSE
 * file the following copyright and licenses apply:
 *
 * Copyright 2022 RDK Management
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 **/

#include <unistd.h>
#include <iostream>
#include <fstream>
#include <memory>
#include "Module.h"
#include "StringUtils.h"

namespace WPEFramework {
class RegionalResolutionConfig : public Core::JSON::Container
        {
        private:
            RegionalResolutionConfig(const RegionalResolutionConfig &) = delete;
            RegionalResolutionConfig &operator=(const RegionalResolutionConfig &) = delete;

        public:
            class Region : public Core::JSON::Container
            {
            public:
                Region()
                : Core::JSON::Container()
                {
                    Add(_T("countryCodes"), &countryCodes);
                    Add(_T("paths"), &paths);
                }

                Region(const Region& other)
                : Core::JSON::Container(),
                  countryCodes(other.countryCodes),
                  paths(other.paths)
                {
                    Add(_T("countryCodes"), &countryCodes);
                    Add(_T("paths"), &paths);
                }
                Region& operator=(const Region& other)
                {
                    if (this != &other) {
                        countryCodes = other.countryCodes;
                        paths = other.paths;
                    }
                    return *this;
                }
                ~Region() {}

                Core::JSON::ArrayType<Core::JSON::String> countryCodes;
                Core::JSON::ArrayType<Core::JSON::String> paths;

                bool HasCountryCode(const std::string& country) const {
                    auto index = countryCodes.Elements();
                    while (index.Next()) {
                        std::string code = index.Current().Value();
                        // Case-insensitive equality using StringUtils::toLower
                        if (StringUtils::toLower(code) == StringUtils::toLower(country)) {
                            return true;
                        }
                    }
                    return false;
                }

                std::vector<std::string> GetPaths() const {
                    std::vector<std::string> result;
                    auto index = paths.Elements();
                    while (index.Next()) {
                        result.push_back(index.Current().Value().c_str());
                    }
                    return result;
                }
            };

            RegionalResolutionConfig()
            : Core::JSON::Container()
            {
                Add(_T("defaultCountryCode"), &defaultCountryCode);
                Add(_T("regions"), &regions);
            }
            ~RegionalResolutionConfig() {}

            std::vector<std::string> GetPathsForCountry(const std::string& country) const {
            }

        public:
            Core::JSON::String defaultCountryCode;
            Core::JSON::ArrayType<Region> regions;
        };
}
int main(int argc, char const* argv[])
{
    std::ifstream resolutionConfigFile("sample.json");
    std::string configContent((std::istreambuf_iterator<char>(resolutionConfigFile)), std::istreambuf_iterator<char>());
    WPEFramework::RegionalResolutionConfig regionalConfig;
    WPEFramework::Core::OptionalType<WPEFramework::Core::JSON::Error> error;
    resolutionConfigFile.close();
    if (regionalConfig.FromString(configContent, error) == false)
    {
        printf("Error in parsing the file  %s:\n", (error.IsSet() ? error.Value().Message().c_str() : "Unknown"));
    } else {
        printf("Success in parsing\n");
    }

    return EXIT_SUCCESS;
}
