#pragma once
#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/config/ConfigValue.hpp>
#include <string>

inline HANDLE PHANDLE = nullptr;

class KineticState;
inline KineticState* g_pKineticState = nullptr;

// Constructed-once config values. CConfigValue does its name lookup in the
// constructor and is meant to be built once and read many times: the pointer
// to the underlying value never changes after PLUGIN_INIT, and Hyprland
// re-binds registered CConfigValues on config reload. Reading *var is then a
// pointer dereference instead of a per-event name lookup.
//
// Function-local static (via kineticConfig()) so construction happens on first
// use, i.e. after PLUGIN_INIT has registered the values.
struct KineticConfigValues {
    CConfigValue<Config::INTEGER>  enabled{"plugin:kinetic-scroll:enabled"};
    CConfigValue<Config::INTEGER>  stopOnTargetChange{"plugin:kinetic-scroll:stop_on_target_change"};
    CConfigValue<Config::INTEGER>  disableInBrowser{"plugin:kinetic-scroll:disable_in_browser"};
    CConfigValue<Config::INTEGER>  debug{"plugin:kinetic-scroll:debug"};
    CConfigValue<Config::INTEGER>  stopOnClick{"plugin:kinetic-scroll:stop_on_click"};
    CConfigValue<Config::INTEGER>  stopOnFocus{"plugin:kinetic-scroll:stop_on_focus"};
    CConfigValue<Config::INTEGER>  intervalMs{"plugin:kinetic-scroll:interval_ms"};
    CConfigValue<Config::FLOAT>    decel{"plugin:kinetic-scroll:decel"};
    CConfigValue<Config::FLOAT>    minVelocity{"plugin:kinetic-scroll:min_velocity"};
    CConfigValue<Config::FLOAT>    deltaMultiplier{"plugin:kinetic-scroll:delta_multiplier"};
    CConfigValue<Config::STRING>   disabledClasses{"plugin:kinetic-scroll:disabled_classes"};
};

inline const KineticConfigValues& kineticConfig() {
    // Non-const on purpose: Hyprland re-binds registered CConfigValues on
    // config reload (CConfigValueBase::flushCaches), which mutates them. We
    // still expose a const& so plugin code can only read.
    static KineticConfigValues values;
    return values;
}
