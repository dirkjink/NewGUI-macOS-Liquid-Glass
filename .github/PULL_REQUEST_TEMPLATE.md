## What

<!-- What does this PR change? -->

## Why

<!-- Why is the change needed? Link the issue, if there is one: Fixes #... -->

## Checklist

- [ ] `cmake --workflow --preset ci` passes locally (build and tests, warnings as errors)
- [ ] `cmake --build --preset asan` and `ctest --preset asan` pass
- [ ] Behavior changes are covered by tests, changed controls by reference images
- [ ] New measurements are in `docs/mac-look-measurements.md`, with their source
- [ ] README is updated where needed
