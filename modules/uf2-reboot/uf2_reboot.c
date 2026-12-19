/* Make ZMK's &bootloader key enter the XIAO SAMD21 UF2 bootloader.
 * The UF2 bootloader stays in flashing mode if this magic value is in the
 * last word of RAM at reset (the same thing a double-tap on RST does). */
#include <zephyr/kernel.h>
#include <zephyr/sys/reboot.h>
#include <zephyr/devicetree.h>
#include <soc.h>

#define RST_UF2 0x57
#define DOUBLE_TAP_MAGIC 0xf01669ef

void sys_arch_reboot(int type)
{
	if (type == RST_UF2) {
		volatile uint32_t *top = (uint32_t *)(DT_REG_ADDR(DT_NODELABEL(sram0)) +
						      DT_REG_SIZE(DT_NODELABEL(sram0)));
		top[-1] = DOUBLE_TAP_MAGIC;
	}
	NVIC_SystemReset();
}
