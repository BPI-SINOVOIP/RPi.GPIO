#ifndef BPI_CM9_H
#define BPI_CM9_H

/*
 * Banana Pi BPI-CM9 (Amlogic A311Y3) on a CM4-style carrier (CM9 IO board / CM7 carrier).
 * The 40-pin header follows the Raspberry Pi layout; the carrier schematic
 * nets HD-PIN03..HD-PIN40 map to the SoC pads below.
 *
 * Pin numbers are Linux GPIO numbers of the vendor 6.12 kernel:
 * GPIOA is gpiochip576 (20 lines) and GPIOD is gpiochip628 (18 lines).
 * The register backend decodes these numbers into A9 GPIO bank registers.
 */
#ifndef BPI_A9_GPIO_PIN_BASE
#define BPI_A9_GPIOA(n) (576 + (n))
#define BPI_A9_GPIOD(n) (628 + (n))
#endif

const int pinToGpio_BPI_CM9[64] =
{
   BPI_A9_GPIOD(16), BPI_A9_GPIOA(1),    // 0, 1:  phys 11, 12
   BPI_A9_GPIOD(5),  BPI_A9_GPIOD(4),    // 2, 3:  phys 13, 15
   BPI_A9_GPIOD(11), BPI_A9_GPIOD(10),   // 4, 5:  phys 16, 18
   BPI_A9_GPIOA(17), BPI_A9_GPIOD(17),   // 6, 7:  phys 22, 7
   BPI_A9_GPIOA(12), BPI_A9_GPIOA(13),   // 8, 9:  phys 3, 5
   BPI_A9_GPIOA(16), BPI_A9_GPIOA(11),   // 10, 11: phys 24, 26
   BPI_A9_GPIOA(8),  BPI_A9_GPIOA(9),    // 12, 13: phys 19, 21
   BPI_A9_GPIOA(10), BPI_A9_GPIOD(8),    // 14, 15: phys 23, 8
   BPI_A9_GPIOD(9),  -1,                 // 16, 17: phys 10, -
   -1, -1, -1,                           // 18..20
   BPI_A9_GPIOA(5),  BPI_A9_GPIOA(4),    // 21, 22: phys 29, 31
   BPI_A9_GPIOA(3),  BPI_A9_GPIOA(2),    // 23, 24: phys 33, 35
   BPI_A9_GPIOA(0),  BPI_A9_GPIOA(15),   // 25, 26: phys 37, 32
   BPI_A9_GPIOA(14), BPI_A9_GPIOA(7),    // 27, 28: phys 36, 38
   BPI_A9_GPIOA(6),  BPI_A9_GPIOA(18),   // 29, 30: phys 40, 27
   BPI_A9_GPIOA(19),                     // 31: phys 28
   -1, -1, -1, -1, -1, -1, -1, -1,
   -1, -1, -1, -1, -1, -1, -1, -1,
   -1, -1, -1, -1, -1, -1, -1, -1,
   -1, -1, -1, -1, -1, -1, -1, -1,
};

const int pinTobcm_BPI_CM9[64] =
{
   BPI_A9_GPIOA(18), BPI_A9_GPIOA(19),   // BCM 0, 1:   phys 27, 28
   BPI_A9_GPIOA(12), BPI_A9_GPIOA(13),   // BCM 2, 3:   phys 3, 5
   BPI_A9_GPIOD(17), BPI_A9_GPIOA(5),    // BCM 4, 5:   phys 7, 29
   BPI_A9_GPIOA(4),  BPI_A9_GPIOA(11),   // BCM 6, 7:   phys 31, 26
   BPI_A9_GPIOA(16), BPI_A9_GPIOA(9),    // BCM 8, 9:   phys 24, 21
   BPI_A9_GPIOA(8),  BPI_A9_GPIOA(10),   // BCM 10, 11: phys 19, 23
   BPI_A9_GPIOA(15), BPI_A9_GPIOA(3),    // BCM 12, 13: phys 32, 33
   BPI_A9_GPIOD(8),  BPI_A9_GPIOD(9),    // BCM 14, 15: phys 8, 10
   BPI_A9_GPIOA(14), BPI_A9_GPIOD(16),   // BCM 16, 17: phys 36, 11
   BPI_A9_GPIOA(1),  BPI_A9_GPIOA(2),    // BCM 18, 19: phys 12, 35
   BPI_A9_GPIOA(7),  BPI_A9_GPIOA(6),    // BCM 20, 21: phys 38, 40
   BPI_A9_GPIOD(4),  BPI_A9_GPIOD(11),   // BCM 22, 23: phys 15, 16
   BPI_A9_GPIOD(10), BPI_A9_GPIOA(17),   // BCM 24, 25: phys 18, 22
   BPI_A9_GPIOA(0),  BPI_A9_GPIOD(5),    // BCM 26, 27: phys 37, 13
   -1, -1, -1, -1,
   -1, -1, -1, -1, -1, -1, -1, -1,
   -1, -1, -1, -1, -1, -1, -1, -1,
   -1, -1, -1, -1, -1, -1, -1, -1,
   -1, -1, -1, -1, -1, -1, -1, -1,
};

const int physToGpio_BPI_CM9[64] =
{
   -1,                                   // 0
   -1, -1,                               // 1, 2:   3V3, 5V
   BPI_A9_GPIOA(12), -1,                 // 3, 4:   I2C_I SDA, 5V
   BPI_A9_GPIOA(13), -1,                 // 5, 6:   I2C_I SCL, GND
   BPI_A9_GPIOD(17), BPI_A9_GPIOD(8),    // 7, 8:   GPIO, UART_E TX
   -1, BPI_A9_GPIOD(9),                  // 9, 10:  GND, UART_E RX
   BPI_A9_GPIOD(16), BPI_A9_GPIOA(1),    // 11, 12
   BPI_A9_GPIOD(5),  -1,                 // 13, 14: GPIO, GND
   BPI_A9_GPIOD(4),  BPI_A9_GPIOD(11),   // 15, 16
   -1, BPI_A9_GPIOD(10),                 // 17, 18: 3V3, GPIO
   BPI_A9_GPIOA(8),  -1,                 // 19, 20: SPI_C MOSI, GND
   BPI_A9_GPIOA(9),  BPI_A9_GPIOA(17),   // 21, 22: SPI_C MISO, GPIO
   BPI_A9_GPIOA(10), BPI_A9_GPIOA(16),   // 23, 24: SPI_C CLK, GPIO
   -1, BPI_A9_GPIOA(11),                 // 25, 26: GND, SPI_C SS0
   BPI_A9_GPIOA(18), BPI_A9_GPIOA(19),   // 27, 28
   BPI_A9_GPIOA(5),  -1,                 // 29, 30: GPIO, GND
   BPI_A9_GPIOA(4),  BPI_A9_GPIOA(15),   // 31, 32
   BPI_A9_GPIOA(3),  -1,                 // 33, 34: GPIO, GND
   BPI_A9_GPIOA(2),  BPI_A9_GPIOA(14),   // 35, 36
   BPI_A9_GPIOA(0),  BPI_A9_GPIOA(7),    // 37, 38
   -1, BPI_A9_GPIOA(6),                  // 39, 40: GND, GPIO
   -1, -1, -1, -1, -1, -1, -1, -1,       // 41..48
   -1, -1, -1, -1, -1, -1, -1, -1,       // 49..56
   -1, -1, -1, -1, -1, -1, -1,           // 57..63
};

#endif
