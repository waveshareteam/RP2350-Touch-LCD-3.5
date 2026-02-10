from machine import Pin, SPI
import time

LCD_WIDTH  = 320
LCD_HEIGHT = 480

LCD_DC  = 20
LCD_CS  = 21
SCK     = 18
MOSI    = 19
MISO    = None
LCD_RST = 23
LCD_BL  = 22

class lcd_st7789:
    def __init__(self):
        self.width = LCD_WIDTH
        self.height = LCD_HEIGHT
        
        self.cs  = Pin(LCD_CS,  Pin.OUT)
        self.rst = Pin(LCD_RST, Pin.OUT)
        self.bl  = Pin(LCD_BL,  Pin.OUT)

        self.bl(1)
        self.cs(1)

        self.bus = SPI(
            0,
            baudrate=230_000_000,
            polarity=0,
            phase=0,
            sck=Pin(SCK),
            mosi=Pin(MOSI),
            miso=MISO
        )
        self.dc = Pin(LCD_DC, Pin.OUT)
        self.dc(1)

        self.lcd_init()

    # Write command
    def write_cmd(self, cmd):
        self.dc(0)
        self.cs(0)
        self.bus.write(bytearray([cmd]))
        self.cs(1)

    # Write data
    def write_data(self, data):
        self.dc(1)
        self.cs(0)
        self.bus.write(bytearray([data]))
        self.cs(1)

    # Init sequence
    def lcd_init(self):
        self.rst(0)
        time.sleep_ms(100)
        self.rst(1)
        time.sleep_ms(100)

        self.write_cmd(0x11)
        time.sleep_ms(120)

        self.write_cmd(0x36)
        self.write_data(0x08)

        self.write_cmd(0x3A)
        self.write_data(0x05)

        self.write_cmd(0xF0)
        self.write_data(0xC3)
        self.write_cmd(0xF0)
        self.write_data(0x96)

        self.write_cmd(0xB4)
        self.write_data(0x01)

        self.write_cmd(0xB7)
        self.write_data(0xC6)

        self.write_cmd(0xC0)
        self.write_data(0x80)
        self.write_data(0x45)

        self.write_cmd(0xC1)
        self.write_data(0x13)

        self.write_cmd(0xC2)
        self.write_data(0xA7)

        self.write_cmd(0xC5)
        self.write_data(0x0A)

        self.write_cmd(0xE8)
        seq = [0x40,0x8A,0x00,0x00,0x29,0x19,0xA5,0x33]
        for d in seq: self.write_data(d)

        self.write_cmd(0xE0)
        seq = [0xD0,0x08,0x0F,0x06,0x06,0x33,0x30,0x33,0x47,0x17,0x13,0x13,0x2B,0x31]
        for d in seq: self.write_data(d)

        self.write_cmd(0xE1)
        seq = [0xD0,0x0A,0x11,0x0B,0x09,0x07,0x2F,0x33,0x47,0x38,0x15,0x16,0x2C,0x32]
        for d in seq: self.write_data(d)

        self.write_cmd(0xF0)
        self.write_data(0x3C)
        self.write_cmd(0xF0)
        self.write_data(0x69)

        time.sleep_ms(120)

        self.write_cmd(0x21)
        self.write_cmd(0x29)

    # Set drawing window
    def set_windows(self, Xstart, Ystart, Xend, Yend):
        self.write_cmd(0x2A)
        for v in [Xstart>>8, Xstart, Xend>>8, Xend]:
            self.write_data(v)

        self.write_cmd(0x2B)
        for v in [Ystart>>8, Ystart, Yend>>8, Yend]:
            self.write_data(v)

        self.write_cmd(0x2C)

    # Draw 1 point
    def draw_point(self, x, y, color):
        self.set_windows(x, y, x, y)
        self.dc(1)
        self.cs(0)
        self.bus.write(bytearray([color >> 8, color & 0xFF]))
        self.cs(1)

    # Draw a square
    def draw_square(self, x, y, s, color):
        self.set_windows(x, y, x + s, y + s)
        self.dc(1)
        self.cs(0)
        pixel = bytearray([color >> 8, color & 0xFF])
        for _ in range((s + 1) * (s + 1)):
            self.bus.write(pixel)
        self.cs(1)

    # Fill screen
    def lcd_fill(self, color):
        line = bytearray([color >> 8, color & 0xFF] * LCD_WIDTH)
        self.set_windows(0, 0, self.width, self.height)
        self.dc(1)
        self.cs(0)
        for _ in range(self.height):
            self.bus.write(line)
        self.cs(1)
