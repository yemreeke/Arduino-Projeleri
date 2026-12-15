# ─────────────────────────────────────────
#   BlueGrays · bluegrays.com
#   micro:bit Talking Board: Numbers in a Robot Voice
# ─────────────────────────────────────────
# Each press of button A shows the next number on the display and says it
# in a robot voice (1 to 9, then 1 again). Button B says hello with an
# open mouth on the display. The speech module only reads English. No
# extra parts are needed.
#
# Pins:
#   LED -> Onboard 5x5 LED display
#   P5 -> Onboard button A
#   P11 -> Onboard button B
#   SPEAKER -> Onboard speaker

from microbit import *
import speech

# ============ SETTINGS ============
LOOP_MS = 50         # Loop pause (ms)
GREETING = "Hello, I am a micro bit."

# speech reads words written in English, so each number is written as a word.
WORDS = ["one", "two", "three", "four", "five", "six", "seven", "eight", "nine"]

count = 0
display.show(Image.HAPPY)

while True:
    if button_a.was_pressed():
        count = count % len(WORDS) + 1
        display.show(count)
        speech.say(WORDS[count - 1])
    if button_b.was_pressed():
        # The mouth is open (SURPRISED) while talking and a smile comes back after.
        display.show(Image.SURPRISED)
        speech.say(GREETING)
        display.show(Image.HAPPY)
    sleep(LOOP_MS)
