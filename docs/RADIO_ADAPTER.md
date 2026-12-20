# GTA SA radio adapter — verification required

The wheel core only returns a selected slot. A separate adapter must translate that slot into the correct GTA SA radio-station ID and request a retune.

Before enabling retuning, verify for each supported game build:
- Correct radio station enum/order, including Radio Off and User Track Player behavior.
- Correct native method and calling convention for the target ABI.
- Whether retuning is safe from a HUD/input callback or must be queued to the game thread.
- Behavior when not inside a vehicle, during pause, cutscenes, loading, and mission transitions.

The PSDK exposes a `radioRetuneEvent` event symbol, but an event notification is not by itself proof that it is safe to call the underlying method directly. Do not invent an audio-engine instance pointer or hardcode unverified offsets.

Until the adapter is verified, `Confirm()` only commits the UI selection state; it must not pretend that the in-game station changed.
