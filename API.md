# NST Stage API

NST creates a tilted virtual stage on sloped terrain. Other mods can use this API to perform their own alignment within that stage.

## Integration

Include `NSTStageAPI.h` and resolve the required functions from `TMS_NSFWSceneTilt.dll` using `GetProcAddress`. See `NSTAPIExample.cpp` for a usage example. NST is an optional dependency.

## Functions

| Function | Purpose |
| --- | --- |
| `NST_QueryActorTilt` | Check whether an actor belongs to the published stage. |
| `NST_QueryStage` | Get the stage state and coordinate frame. |
| `NST_SetStageOffset` | Submit or release an absolute parent-local offset. |
| `NST_BeginStageScope` | Begin synchronized access. |
| `NST_EndStageScope` | End synchronized access. |
| `NST_WithdrawPreStageOffset` | Remove your own tracked offset written before NST took over. |

## Usage

1. Begin a scope at a safe game update point on the main thread and query the participating actors. Initialize `NSTStage` with the correct size and version before querying; invalid query buffers also return 0.
2. If NST is absent, the required exports are unavailable, or all actors are `UNMANAGED`, use your original logic. If any actor is `PENDING`, actor states are mixed, or stage tokens differ, wait.
3. When all actors are `READY` with matching thread, epoch and revision, solve in stage space and submit the resulting parent-local offsets through `NST_SetStageOffset`.
4. End the scope on every exit, on the same thread. Do not hold it across frames.

The stage rotation `Q` is row-major, with world pivot `C`. Convert a world point to stage space with `C + Q^T * (p - C)`; reverse with `C + Q * (p - C)`. Only transform samples from the managed skeleton subtree, not the outer Actor3D. Convert stage displacements to parent-local space before submission.

Use a unique nonzero owner ID, one owner per actor. Submit absolute offsets, not deltas; zero releases ownership. Clear cached results when epoch or revision changes. Withdraw any tracked pre-stage offset before acquiring ownership and re-query after a successful withdrawal. Never bypass a rejected API operation with a direct transform write.
