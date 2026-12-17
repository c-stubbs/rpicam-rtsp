#pragma once

#include <toml++/toml.h>

class ApiConfig {

    public:
        static ApiConfig fromToml(const toml::table& config);
        ApiConfig(bool run, std::string log_level);

        void validate() const;
        toml::table toToml() const;

        static constexpr std::string_view kTomlKey = "api";

        std::string log_level;
        bool run;

    private:

};
