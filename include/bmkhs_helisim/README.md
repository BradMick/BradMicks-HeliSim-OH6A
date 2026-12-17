# HeliSim Core headers - vendored copy

A copy of the HeliSim Core headers this pack includes, committed so the pack
builds with nothing but `hemtt build` - no submodule, no junction, no setup step.

**Matches HeliSim Core 1.6.2.0.** Requires HeliSim Core 1.6.2.0 or later: the cyclic's lift tables and the key rates need it.

**Do not edit these files here.** Change them in HeliSim Core, then copy them
back over. The procedure is in HeliSim Core's `docs/AIRCRAFT_GUIDE.md` under
"Building your mod against Core's headers".

| Header | Included by |
|---|---|
| `fmOverride.hpp` | `addons/helisim/config/cfgVehicles.hpp` - the flight model override block |
| `edenAttributes.hpp` | `addons/helisim/config/cfgVehicles.hpp` - the editor's Hot Start checkbox |

A no-systems aircraft needs only these two. Add the others (`hitPoints.hpp`,
`controlMacros.hpp`, `functions/.../*.hpp`) when the pack starts including them.
