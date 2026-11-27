#include "bt_dm.h"
#include "bt_stack.h"
#include "ble_main.h"

void bt_main_init(void)
{
    bt_dm_init();
    bt_stack_init();
    ble_main_init();
}
