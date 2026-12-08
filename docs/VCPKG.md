# vcpkg

The look obtains all third-party libraries through [vcpkg](https://learn.microsoft.com/vcpkg/) in manifest mode, like NewGUI. The look itself needs only NewGUI's core, which does without third-party libraries; its tests render it with Skia and compare with Blend2D (feature `tests`). The preset `base` inherits the preset `vcpkg`, so every preset gets vcpkg's toolchain; `VCPKG_ROOT` must be set wherever the workspace is configured. The presets choose the features (`VCPKG_MANIFEST_FEATURES`): `tests` for testing, none for the look as it is shipped (`package`) and for fuzzing (`fuzz`).

## Setup on a new machine

```sh
git clone --filter=blob:none https://github.com/microsoft/vcpkg.git ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
export VCPKG_ROOT=~/vcpkg PATH=~/vcpkg:$PATH
```

On Windows, `bootstrap-vcpkg.bat -disableMetrics` accordingly. Keep `~/vcpkg` up to date with `git -C ~/vcpkg pull && ~/vcpkg/bootstrap-vcpkg.sh -disableMetrics`; the registry's baseline does not depend on this checkout (rule V2).

`-disableMetrics` turns off vcpkg's telemetry, which is otherwise on; in CI the environment variable `VCPKG_DISABLE_METRICS` does that ([vcpkg privacy](https://learn.microsoft.com/vcpkg/about/privacy)).

## Rules

**V1. One manifest, in the root directory of the workspace.** The package `libmaclook` has none of its own. Besides the dependencies, the manifest names the workspace: `name`, `version-semver` (the release version, equal to the `project()` in the top-level `CMakeLists.txt`, checked by the release workflow), `description`, `homepage`, and `license`. *Why:* this way the workspace uses one version of each dependency. A package built on its own takes the same manifest via `-DVCPKG_MANIFEST_DIR=<root directory>` and the features via `-DVCPKG_MANIFEST_FEATURES=…` (recipe below).

**V2. The registry is pinned in `vcpkg-configuration.json`, not with `builtin-baseline`.** The baseline is NewGUI's (`external/NewGUI/vcpkg-configuration.json`): the look builds NewGUI along with it, with its overlay ports, and so also with its versions. It is updated together with NewGUI, in a commit of its own. *Why:* with a `git` registry, vcpkg fetches the registry itself; every vcpkg checkout works, even a shallow one. `builtin-baseline`, by contrast, reads the history of the checkout in `VCPKG_ROOT`; a shallow checkout then fails with "failed to `git show` versions/baseline.json".

**V3. Packages know only `find_package` and export names.** No vcpkg-specific CMake code in a package. *Why:* vcpkg remains a decision of the workspace in `CMakePresets.json` and in the manifest; the same package builds against the distribution's packages or an installation. Dependencies come as imported targets with system include directories; their warnings do not reach the build.

**V4. An exported library calls `find_dependency` in the package configuration for every linked dependency** (`libmaclook/cmake/libmaclook-config.cmake.in`: NewGUI). Whoever uses the installation needs the dependency themselves: from their own vcpkg or via `CMAKE_PREFIX_PATH`.

**V5. `VCPKG_ROOT` comes from the environment, never from `CMakePresets.json`.** The shell and CI export it; an IDE that does not inherit the shell's environment gets it from a user preset (recipe below). *Why:* the path is different on every machine. Without it, configuring aborts with "Could not find toolchain file: /scripts/buildsystems/vcpkg.cmake".

**V6. The overlay ports are NewGUI's** (`external/NewGUI/vcpkg-ports/`, registered in `vcpkg-configuration.json`). The look has none of its own. *Why:* an overlay port takes precedence over the registry; NewGUI's libraries must be built with the ports NewGUI tests them with.

**V7. CI keeps vcpkg's caches between runs:** the binary cache (`VCPKG_BINARY_SOURCES`) per compiler and feature set (`.github/actions/setup-vcpkg` and `save-vcpkg`). *Why:* a run with a cache restores every dependency instead of building it; Skia alone otherwise takes 10 to 20 minutes.

## What changes in the workspace

- **Temporary files** stay under `build/`: each preset installs its dependencies to `build/<preset>/vcpkg_installed/`. vcpkg's own working directories are in `VCPKG_ROOT`, its caches in `~/.cache/vcpkg/`. `/vcpkg_installed/` is ignored in case someone runs `vcpkg install` by hand in the root directory.
- **Presets share the binary packages:** another preset restores the dependencies from the binary cache instead of building them again.
- **Multi-config** links the debug libraries in Debug and the release libraries in Release.
- **Sanitizers** do not reach the dependencies: vcpkg builds them with the flags of its triplet, not with those of the preset `asan`. NewGUI, on the other hand, is built along with the workspace, with the preset's flags.
- **Inventory:** the direct dependencies are in `vcpkg.json`; their versions follow from the baseline. For every installed port, transitive ones included, vcpkg writes an SPDX file and the copyright: `build/<preset>/vcpkg_installed/<triplet>/share/<port>/vcpkg.spdx.json`.

## SBOM and vulnerability scan

`.github/scripts/vcpkg-sbom.py` combines vcpkg's SPDX files into one SPDX 2.3 document: the look (version from the top-level `CMakeLists.txt`) depends on NewGUI (the commit of the submodule) and on every vcpkg port it ships. vcpkg's helper ports (`vcpkg-cmake` …) and pure host tools are missing from it, as is the feature `tests`: the manifest is installed without features. Today the look ships no port. The SBOM is deterministic; the same commit produces the same bytes.

`.github/scripts/osv-scan.py` queries the [OSV](https://osv.dev/) database for the upstream source of each port (Git repository and tag or commit, as vcpkg records them) and fails on a known vulnerability. The build workflow runs both on every PR, on `main`, and weekly (job "Dependency vulnerability scan", outside the required check: a new report must not block unrelated PRs); every release gets the SBOM as an asset.

An exception is added only for a vulnerability that cannot be fixed yet and is demonstrably not exploitable here, with a rationale and an expiry date in `osv-scanner.toml`; the gate itself is never removed.

```sh
vcpkg install --triplet x64-linux --x-install-root=build/sbom/vcpkg_installed
python3 .github/scripts/vcpkg-sbom.py build/sbom/vcpkg_installed/x64-linux build/sbom/newgui-macos-liquid-glass.spdx.json
python3 .github/scripts/osv-scan.py build/sbom/newgui-macos-liquid-glass.spdx.json
```

## Recipes

**Adding a dependency:** add the port to `vcpkg.json`, for a dependency of the tests only in the feature `tests`. Then in the package:

```cmake
if(NOT TARGET fmt::fmt)
	find_package(fmt CONFIG REQUIRED)
endif()
target_link_libraries(libmaclook PRIVATE fmt::fmt)
```

and the matching `find_dependency` in `libmaclook/cmake/libmaclook-config.cmake.in` (rule V4).

**Updating the baseline:** together with NewGUI (rule V2), to its baseline:

```sh
jq -r '."default-registry".baseline' external/NewGUI/vcpkg-configuration.json
```

**Building the package on its own, against an installed NewGUI, then its functional tests against the installation:**

```sh
TC=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
ARGS="-G Ninja --toolchain $TC -DVCPKG_MANIFEST_DIR=$PWD -DVCPKG_MANIFEST_FEATURES=tests"
cmake -S external/NewGUI/libngui -B build/libngui $ARGS -DLIBNGUI_BUILD_TESTS=OFF \
	-DLIBNGUI_BUILD_TESTKIT=ON -DLIBNGUI_WITH_SKIA=ON -DLIBNGUI_WITH_BLEND2D=ON
cmake --build build/libngui && cmake --install build/libngui --prefix /opt/ngui
cmake -S libmaclook -B build/libmaclook $ARGS -DCMAKE_PREFIX_PATH=/opt/ngui
cmake --build build/libmaclook && ctest --test-dir build/libmaclook
cmake --install build/libmaclook --prefix /opt/ngui
cmake -S libmaclook/tests -B build/libmaclook-tests $ARGS -DCMAKE_PREFIX_PATH=/opt/ngui
cmake --build build/libmaclook-tests && ctest --test-dir build/libmaclook-tests
```

The job `standalone` of the build workflow does exactly that.

**`VCPKG_ROOT` for an IDE** (`CMakeUserPresets.json`, not checked in):

```json
{
  "version": 6,
  "configurePresets": [
    { "name": "dev-local", "inherits": "dev",
      "environment": { "VCPKG_ROOT": "/home/me/vcpkg" } }
  ]
}
```

## References

- [vcpkg: CMake integration](https://learn.microsoft.com/vcpkg/users/buildsystems/cmake-integration)
- [vcpkg: manifest mode](https://learn.microsoft.com/vcpkg/concepts/manifest-mode)
- [vcpkg.json reference](https://learn.microsoft.com/vcpkg/reference/vcpkg-json)
- [vcpkg: privacy](https://learn.microsoft.com/vcpkg/about/privacy)
