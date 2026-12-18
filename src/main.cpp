#include <exception>
#include <filesystem>
#include <toml++/toml.h>
#include <optional>

#include "logger.h"
#include "app.h"
#include "cli_args.h"

std::filesystem::path executable_dir()
{
    return std::filesystem::read_symlink("/proc/self/exe").parent_path();
}

std::optional<std::filesystem::path> getConfigPath()
{
    if (const char* state_directory = std::getenv("STATE_DIRECTORY"))
    {
        return std::filesystem::path(state_directory) / "config.toml";
    }
    else // Running as a user (not systemd service)
    {
        if (const char* xdg_config = std::getenv("XDG_CONFIG_HOME"))
        {
            if (*xdg_config != '\0')
            {
                return std::filesystem::path(xdg_config) / "rpicam-rtsp" / "config.toml";
            }
        }
 
        if (const char* home = std::getenv("HOME"))
        {
            if (*home != '\0')
            {
                return std::filesystem::path(home) / ".config" / "rpicam-rtsp" / "config.toml";
            }
        }

        return std::nullopt;
    }
}

int main(int argc, char *argv[])
{
    Logger log("main", "trace");

    CliArgs cli_args;

    try {
        cli_args.parse(argc, argv);
    }
    catch (const cxxopts::exceptions::exception& e)
    {
        log.critical("Fatal error: {}", e.what());
        log.critical("Use --help for usage information");
        return 1;
    }
    
    if (cli_args.hasHelp())
        return 0;
    
    toml::table config_toml;
    std::filesystem::path config_path;

    if (auto config_path_string = cli_args.configPath()) {
        config_path = std::filesystem::absolute(*config_path_string);
            
        if (std::filesystem::exists(config_path)) {
            config_toml = toml::parse_file(config_path.string());
        }
        else {
            log.critical("Fatal error: config file not found");
            return 1;
        }
    }
    else {

        if (auto get_config_path = getConfigPath())
        {
            config_path = *get_config_path;
        }
        else
        {
            log.critical("Fatal error: unable to determine path to config file");
            return 1;
        }

        if (std::filesystem::exists(config_path) && cli_args.useCachedConfig()) {
            config_toml = toml::parse_file(config_path.string());
        }
        else if (std::filesystem::exists("/etc/rpicam-rtsp/config.toml")) {
            config_toml = toml::parse_file("/etc/rpicam-rtsp/config.toml");
        }
        else {
            log.critical("Fatal error: config file not found");
            return 1;
        }
    }

    AppConfig app_config = AppConfig::fromToml(config_toml);

    cli_args.applyOverridesTo(app_config);

    try {
        App app(app_config, config_path);
        return app.run(argc, argv);
    }
    catch (const std::exception& e)
    {
        log.critical("Fatal error: {}", e.what());
        return 1;
    }
}

