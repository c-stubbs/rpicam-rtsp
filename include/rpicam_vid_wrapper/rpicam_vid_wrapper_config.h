#pragma once

#include <toml++/toml.h>
#include <string>

class RpiCamVidWrapperConfig {

    public:
        static RpiCamVidWrapperConfig fromToml(const toml::table& config);
        RpiCamVidWrapperConfig(int width, int height, int framerate, int bitrate, int port, std::vector<std::string> raw_args, bool run, std::string log_level);

        static constexpr std::string_view kTomlKey = "rpicam_vid";

        int width;
        int height;
        int framerate;
        int bitrate;
        int port;
        std::string log_level;
        std::vector<std::string> raw_args;
        bool run;

        void validate() const;
        toml::table toToml() const;

    private:

        void validateResolution() const;
        void validateFramerate() const;
        void validateBitrate() const;
        void validatePort() const;

};
