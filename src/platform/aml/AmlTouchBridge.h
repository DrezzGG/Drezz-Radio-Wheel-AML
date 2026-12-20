#pragma once

// This adapter is compiled only by the Android/AML plugin target.
// The platform-independent core remains buildable without the AML PSDK.

namespace drezz::radio::aml {
void RegisterTouchBridge();
}
