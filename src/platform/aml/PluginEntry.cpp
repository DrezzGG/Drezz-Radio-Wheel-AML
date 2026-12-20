#include <mod/amlmod.h>

#include "RadioWheelAmlAdapter.h"

MYMOD(net.drezz.radiowheel, Drezz Radio Wheel AML, 0.2.0, Drezz)

ON_MOD_LOAD() {
    drezz::radio::aml::RegisterRadioWheelAmlAdapter();
}
