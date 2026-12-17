#pragma once

#include <toml++/impl/forward_declarations.hpp>
#include <toml++/toml.h>
#include <string>

class RtspServerConfig {

    public:
        static RtspServerConfig fromToml(const toml::table& config);
        RtspServerConfig(int port, int udp_port, std::string mount_point, std::string pipeline, bool run, std::string log_level);

        static constexpr std::string_view kTomlKey = "rtsp_server";

        int port;
        int udp_port;
        std::string mount_point;
        std::string pipeline;
        bool run;
        std::string log_level;

        void validate() const;
        toml::table toToml() const;

    private:
        void validatePort() const;
        void validateUdpPort() const;
        void validateMountPoint() const;

};
