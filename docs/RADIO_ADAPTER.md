# GTA SA radio adapter — verification required

The wheel core only returns a selected slot. A separate adapter must translate that slot into the correct GTA SA radio-station ID and request a retune.

Before enabling retuning, verify for each supported game build:
- Correct radio station enum/order, including Radio Off and User Track Player behavior.
- Correct native method and calling convention for the target ABI.
- Whether retuning is safe from a HUD/input callback or must be queued to the game thread.
- Behavior when not inside a vehicle, during pause, cutscenes, loading, and mission transitions.

The PSDK declares `CAudioEngine::RetuneRadio(i8 stationId)` and exposes the
`AudioEngine` global object for both supported ABIs. The station enum defines
`RS_CLASSIC_HIP_HOP=1` through `RS_MP3=12`; the adapter maps wheel slots 0..11
to those IDs and calls `AudioEngine.RetuneRadio()` on the game thread after
confirmation. `RS_POLICE_BAND=0` and `RS_OFF=13` are not included in the 12
wheel sectors. Runtime behavior still requires an NDK build and in-game test,
including checks while on foot, paused, in cutscenes, and during mission audio.
