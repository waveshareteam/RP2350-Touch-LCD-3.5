from ST7789 import lcd_st7789
from FT6336U import touch_ft6336u
import time
import machine

LCD_WIDTH = 320
LCD_HEIGHT = 480

machine.freq(230_000_000)

lcd = lcd_st7789()
# lcd.set_bl_light(65535)
lcd.lcd_fill(0xf800)
time.sleep(0.5)
lcd.lcd_fill(0x07e0)
time.sleep(0.5)
lcd.lcd_fill(0x001f)
time.sleep(0.5)
lcd.lcd_fill(0xffff)

touch = touch_ft6336u(mode=0)

while True:
    points = touch.get_touch_xy()

    if points:
        for p in points:
            x = LCD_WIDTH - p['x']
            y = p['y']
            lcd.draw_square(x, y, 4, 0xF800)   # draw a red square
            print("Touch:", x, y)

    time.sleep_ms(10)