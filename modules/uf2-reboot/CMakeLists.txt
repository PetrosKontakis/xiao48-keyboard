if(CONFIG_BOOTLOADER_BOSSA_ADAFRUIT_UF2)
  zephyr_library()
  zephyr_library_sources(uf2_reboot.c)
endif()
