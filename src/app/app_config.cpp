#include "app_config.h"
#include "rpicam_vid_wrapper_config.h"
#include "rtsp_server_config.h"

AppConfig AppConfig::fromToml(const toml::table& config)
{
    return AppConfig{config["app"]["log_level"].value_or("info"),
                     RtspServerConfig::fromToml(config),
                     RpiCamVidWrapperConfig::fromToml(config),
                     ApiConfig::fromToml(config)};
}

AppConfig::AppConfig(std::string log_level, RtspServerConfig rtsp_server_config, RpiCamVidWrapperConfig rpicam_vid_wrapper_config, ApiConfig api_config)
    : log_level(log_level)
    , rtsp_server_config(rtsp_server_config)
    , rpicam_vid_wrapper_config(rpicam_vid_wrapper_config)
    , api_config(api_config)
{
    validate();
}

void AppConfig::validate() const
{
    // TODO
}

toml::table AppConfig::toToml() const
{
    toml::table table;
    table.insert(RtspServerConfig::kTomlKey, rtsp_server_config.toToml());
    table.insert(RpiCamVidWrapperConfig::kTomlKey, rpicam_vid_wrapper_config.toToml());
    table.insert(ApiConfig::kTomlKey, api_config.toToml());

    return table;
}
