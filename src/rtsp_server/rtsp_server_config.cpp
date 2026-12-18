#include "rtsp_server_config.h"
#include <stdexcept>

RtspServerConfig RtspServerConfig::fromToml(const toml::table& config)
{
    return RtspServerConfig{config[kTomlKey]["port"].value_or(8554),
                            config[kTomlKey]["udp_port"].value_or(5000),
                            config[kTomlKey]["mount_point"].value_or("stream"),
                            config[kTomlKey]["pipeline"].value_or(""),
                            config[kTomlKey]["run"].value_or(true),
                            config[kTomlKey]["log_level"].value_or("info")};
}

RtspServerConfig::RtspServerConfig(int port, int udp_port, std::string mount_point, std::string pipeline, bool run, std::string log_level)
    : port(port)
    , udp_port(udp_port)
    , mount_point(mount_point)
    , pipeline(pipeline)
    , run(run)
    , log_level(log_level)
{
    validate();
}

void RtspServerConfig::validate() const
{
    validatePort();
    validateUdpPort();
    validateMountPoint();
}

toml::table RtspServerConfig::toToml() const
{
    toml::table table;
    table.insert("port", port);
    table.insert("udp_port", udp_port);
    table.insert("mount_point", mount_point);
    table.insert("pipeline", pipeline);
    table.insert("run", run);
    table.insert("log_level", log_level);

    return table;
}

void RtspServerConfig::validatePort() const
{
    if (port <= 0 || port > 65535)
    {
        throw std::runtime_error("Invalid port " + std::to_string(port));
    }
}

void RtspServerConfig::validateUdpPort() const
{
    if (udp_port <= 0 || udp_port > 65535)
    {
        throw std::runtime_error("Invalid udp port " + std::to_string(udp_port));
    }
}

void RtspServerConfig::validateMountPoint() const
{
    if (mount_point.empty())
    {
        throw std::runtime_error("Endpoint cannot be empty");
    }
}
