/*

  Quick sketch to enable front panel dualshock connectors for RPSX project
  https://github.com/mcer12/RPSX
  It's configured for two controllers and has a hot plug functionality.
  Solder it to the board according to configured pinout. Use 3.3V version of Arduino Micro!

  Joystick lib:
  https://github.com/MHeironimus/ArduinoJoystickLibrary/tree/master

  Linux fix
  https://github.com/MHeironimus/ArduinoJoystickLibrary/wiki/FAQ#linux-support
  - Arduino micro
  usbhid.quirks=0x2341:0x8037:0x040 (5V version)
  - SparkFun Micro or custom "PlayStation Gamepad" variant
  usbhid.quirks=0x1b4f:0x9204:0x040 (3.3V version)
  usbhid.quirks=0x1b4f:0x9206:0x040 (5V version)
  - While 5V boards will work, it's out of spec and can damage the gamepad! Use only for testing.

*/

#include <avr/wdt.h>
#include <PsxControllerBitBang.h>
#include <Joystick.h>

const byte PIN_PS2_DAT = 5;
const byte PIN_PS2_CMD = 4;
const byte PIN_PS2_ATT = 3;
const byte PIN_PS2_CLK = 2;

const byte PIN_PS2_DAT2 = A3;
const byte PIN_PS2_CMD2 = A2;
const byte PIN_PS2_ATT2 = A1;
const byte PIN_PS2_CLK2 = A0;

//const unsigned long POLLING_INTERVAL = 1000U / 500U;
//const unsigned long POLLING_INTERVAL = 5;

// Send debug messages to serial port
//#define ENABLE_SERIAL_DEBUG

PsxControllerBitBang<PIN_PS2_ATT, PIN_PS2_CMD, PIN_PS2_DAT, PIN_PS2_CLK> psx1;
PsxControllerBitBang<PIN_PS2_ATT2, PIN_PS2_CMD2, PIN_PS2_DAT2, PIN_PS2_CLK2> psx2;

Joystick_* usbStick1 = nullptr;
Joystick_* usbStick2 = nullptr;

#ifdef ENABLE_SERIAL_DEBUG
#define dstart(spd) do {Serial.begin (spd); while (!Serial) {digitalWrite (LED_BUILTIN, (millis () / 500) % 2);}} while (0);
#define debug(...) Serial.print (__VA_ARGS__)
#define debugln(...) Serial.println (__VA_ARGS__)
#else
#define dstart(...)
#define debug(...)
#define debugln(...)
#endif

bool haveController1, haveController2;
int reconnectAttemptController1, reconnectAttemptController2;

/** \brief Dead zone for analog sticks

   If the analog stick moves less than this value from the center position, it
   is considered still.

   \sa ANALOG_IDLE_VALUE
*/
const byte ANALOG_DEAD_ZONE = 50U;

void resetFunc() {
  wdt_enable(WDTO_15MS);
  while (true); // infinite loop without feeding the dog, should reset in 8ms
}

void initController1() {
  if (psx1.begin ()) {
    debugln (F("Controller found!"));
    haveController1 = true;
  }
}

void initController2() {
  if (psx2.begin()) {
    debugln(F("Controller found!"));
    haveController2 = true;
  }
}

void setup () {

  // try 5 times to init the controllers at startup
  for (int i = 0; i < 5; i++) {
    if (!haveController1) {
      initController1();
    }

    if (!haveController2) {
      initController2();
    }
    delay(1);
  }

  if (haveController1) {
    usbStick1 = new Joystick_(
      0x03,
      JOYSTICK_TYPE_MULTI_AXIS,
      PSX_BUTTONS_NO,     // buttonCount
      0,      // hatSwitchCount (0-2)
      true,   // includeXAxis
      true,   // includeYAxis
      true,    // includeZAxis
      true,   // includeRxAxis
      false,   // includeRyAxis
      false,    // includeRzAxis
      false,    // includeRudder
      false,    // includeThrottle
      false,    // includeAccelerator
      false,    // includeBrake
      false   // includeSteering
    );
  }

  if (haveController2) {
    usbStick2 = new Joystick_(
      0x04,
      JOYSTICK_TYPE_MULTI_AXIS,
      PSX_BUTTONS_NO,     // buttonCount
      0,      // hatSwitchCount (0-2)
      true,   // includeXAxis
      true,   // includeYAxis
      true,    // includeZAxis
      true,   // includeRxAxis
      false,   // includeRyAxis
      false,    // includeRzAxis
      false,    // includeRudder
      false,    // includeThrottle
      false,    // includeAccelerator
      false,    // includeBrake
      false   // includeSteering
    );
  }

  dstart (115200);
  debugln (F("Ready!"));

  // Init Joystick library
  if (haveController1) {
    usbStick1->begin(false);   // We'll call sendState() manually to minimize lag
  }
  if (haveController2) {
    usbStick2->begin(false);   // We'll call sendState() manually to minimize lag
  }

  if (haveController1) {
    if (!psx1.enterConfigMode ()) {
      debugln (F("Cannot enter config mode"));
    } else {
      // Try to enable analog sticks
      if (!psx1.enableAnalogSticks ()) {
        debugln (F("Cannot enable analog sticks"));
      }

      if (!psx1.exitConfigMode ()) {
        debugln (F("Cannot exit config mode"));
      }
    }
    // Left stick init
    usbStick1->setXAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 0
    usbStick1->setYAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 1
    // Right stick init
    // Z axis used instead of Rx, Rx used instead of Ry in order to use PC axis 1-0 and 2-3
    usbStick1->setZAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 2
    usbStick1->setRxAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 3
    //usbStick1->setRyAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 4
  }

  if (haveController2) {
    if (!psx2.enterConfigMode()) {
      debugln(F("Cannot enter config mode"));
    } else {
      // Try to enable analog sticks
      if (!psx2.enableAnalogSticks()) {
        debugln(F("Cannot enable analog sticks"));
      }

      if (!psx2.exitConfigMode()) {
        debugln(F("Cannot exit config mode"));
      }
    }
    // Left stick init
    usbStick2->setXAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 0
    usbStick2->setYAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 1
    // Right stick init
    // Z axis used instead of Rx, Rx used instead of Ry in order to use PC axis 1-0 and 2-3
    usbStick2->setZAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 2
    usbStick2->setRxAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 3
    //usbStick2->setRyAxisRange (ANALOG_MIN_VALUE, ANALOG_MAX_VALUE); // Axis 4
  }
}

void loop () {
  static unsigned long last = 0;

  //if (millis () - last >= 20000) {
  //  resetFunc();
  //}

  //  if (millis () - last >= POLLING_INTERVAL) {
  //    last = millis ();
  // }













  //  if (!haveController1) {
  //    initController();
  //  } else {

  if (haveController1) {
    if (!psx1.read()) {
      debugln (F("Controller lost :("));
      //haveController1 = false;
      resetFunc();
    } else {
      byte x, y;

      // Read was successful, so let's make up data for Joystick

      // Buttons first!
      usbStick1->setButton(0, psx1.buttonPressed (PSB_CROSS));
      usbStick1->setButton(1, psx1.buttonPressed (PSB_CIRCLE));
      usbStick1->setButton(2, psx1.buttonPressed (PSB_SQUARE));
      usbStick1->setButton(3, psx1.buttonPressed (PSB_TRIANGLE));
      usbStick1->setButton(4, psx1.buttonPressed (PSB_L1));
      usbStick1->setButton(5, psx1.buttonPressed (PSB_R1));
      usbStick1->setButton(6, psx1.buttonPressed (PSB_L2));
      usbStick1->setButton(7, psx1.buttonPressed (PSB_R2));
      usbStick1->setButton(8, psx1.buttonPressed (PSB_SELECT));
      usbStick1->setButton(9, psx1.buttonPressed (PSB_START));
      usbStick1->setButton(10, psx1.buttonPressed (PSB_L3));		// Only available on DualShock and later controllers
      usbStick1->setButton(11, psx1.buttonPressed (PSB_R3));		// Ditto

      // D-Pad makes up the X/Y axes
      usbStick1->setButton(12, psx1.buttonPressed (PSB_PAD_UP));    // Ditto
      usbStick1->setButton(13, psx1.buttonPressed (PSB_PAD_DOWN));    // Ditto
      usbStick1->setButton(14, psx1.buttonPressed (PSB_PAD_LEFT));    // Ditto
      usbStick1->setButton(15, psx1.buttonPressed (PSB_PAD_RIGHT));    // Ditto

      // Left analog gets mapped to the X/Y rotation axes
      if (psx1.getLeftAnalog (x, y)) {
        usbStick1->setXAxis(x);
        usbStick1->setYAxis(y);
      }

      if (psx1.getRightAnalog (x, y)) {
        usbStick1->setZAxis(x);
        usbStick1->setRxAxis(y);
      }

      /*
        if (psx.buttonPressed (PSB_PAD_UP)) {
        usbStick.setYAxis (ANALOG_MIN_VALUE);
        } else if (psx.buttonPressed (PSB_PAD_DOWN)) {
        usbStick.setYAxis (ANALOG_MAX_VALUE);
        } else {
        usbStick.setYAxis (ANALOG_IDLE_VALUE);
        }


        if (psx.buttonPressed (PSB_PAD_LEFT)) {
        usbStick.setXAxis (ANALOG_MIN_VALUE);
        } else if (psx.buttonPressed (PSB_PAD_RIGHT)) {
        usbStick.setXAxis (ANALOG_MAX_VALUE);
        } else {
        usbStick.setXAxis (ANALOG_IDLE_VALUE);
        }
      */

      /*
              // Right analog is the hat switch
              if (psx.getRightAnalog (x, y)) {		// [0 ... 255]
                // We flip coordinates to avoid having to invert them in atan2()
                int8_t rx = ANALOG_IDLE_VALUE - x - 1;	// [127 ... -128]
                rx = deadify (rx, ANALOG_DEAD_ZONE);

                int8_t ry = ANALOG_IDLE_VALUE - y - 1;
                ry = deadify (ry, ANALOG_DEAD_ZONE);

                if (rx == 0 && ry == 0) {
                  usbStick.setHatSwitch (0, JOYSTICK_HATSWITCH_RELEASE);
                } else {
                   atan2() will yield something between -PI and +PI, so we
                     add 2*PI first to make it always positive, and then we
                     subtract PI / 2 because setHatSwitch() has 0 degrees at
                     north.

                     Also we would need to invert the arguments to atan2()
                     since setHatSwitch() grows clockwise while radians go the
                     other way, but we have already done that when we
                     calculated rx and ry. Smart, huh?

        float angle = atan2 (ry, rx) + 2 * PI - PI / 2;
        uint16_t intAngle = ((uint16_t) (toDegrees (angle) + 0.5)) % 360;
        usbStick.setHatSwitch (0, intAngle);
        }
        }
      */

      // All done, send data for real!
      usbStick1->sendState();
    }
  } else {
    initController1();
    if (haveController1) { // if controller is hotplugged, reset the arduino
      resetFunc();
    }
  }
  //  }











  //  if (!haveController2) {
  //    initController2();
  //  } else {

  if (haveController2) {
    if (!psx2.read()) {
      debugln(F("Controller lost :("));
      //haveController2 = false;
      resetFunc();
    } else {
      byte x, y;

      /* Flash led with buttons, I like this but it introduces a bit of
         lag, so let's keep it disabled by default
      */
      //~ digitalWrite (LED_BUILTIN, !!psx2.getButtonWord());

      // Read was successful, so let's make up data for Joystick

      // Buttons first!
      usbStick2->setButton(0, psx2.buttonPressed(PSB_CROSS));
      usbStick2->setButton(1, psx2.buttonPressed(PSB_CIRCLE));
      usbStick2->setButton(2, psx2.buttonPressed(PSB_SQUARE));
      usbStick2->setButton(3, psx2.buttonPressed(PSB_TRIANGLE));
      usbStick2->setButton(4, psx2.buttonPressed(PSB_L1));
      usbStick2->setButton(5, psx2.buttonPressed(PSB_R1));
      usbStick2->setButton(6, psx2.buttonPressed(PSB_L2));
      usbStick2->setButton(7, psx2.buttonPressed(PSB_R2));
      usbStick2->setButton(8, psx2.buttonPressed(PSB_SELECT));
      usbStick2->setButton(9, psx2.buttonPressed(PSB_START));
      usbStick2->setButton(10, psx2.buttonPressed(PSB_L3));    // Only available on DualShock and later controllers
      usbStick2->setButton(11, psx2.buttonPressed(PSB_R3));    // Ditto


      usbStick2->setButton(12, psx2.buttonPressed(PSB_PAD_UP));    // Ditto
      usbStick2->setButton(13, psx2.buttonPressed(PSB_PAD_DOWN));    // Ditto
      usbStick2->setButton(14, psx2.buttonPressed(PSB_PAD_LEFT));    // Ditto
      usbStick2->setButton(15, psx2.buttonPressed(PSB_PAD_RIGHT));    // Ditto

      // Left analog gets mapped to the X/Y rotation axes
      if (psx2.getLeftAnalog(x, y)) {
        usbStick2->setXAxis(x);
        usbStick2->setYAxis(y);
      }

      if (psx2.getRightAnalog(x, y)) {
        usbStick2->setZAxis(x);
        usbStick2->setRxAxis(y);
      }
      /*
              // D-Pad makes up the X/Y axes
              if (psx2.buttonPressed(PSB_PAD_UP)) {
                usbStick2->setYAxis(ANALOG_MIN_VALUE);
              } else if (psx2.buttonPressed(PSB_PAD_DOWN)) {
                usbStick2->setYAxis(ANALOG_MAX_VALUE);
              } else {
                usbStick2->setYAxis(ANALOG_IDLE_VALUE);
              }

              if (psx2.buttonPressed(PSB_PAD_LEFT)) {
                usbStick2->setXAxis(ANALOG_MIN_VALUE);
              } else if (psx2.buttonPressed(PSB_PAD_RIGHT)) {
                usbStick2->setXAxis(ANALOG_MAX_VALUE);
              } else {
                usbStick2->setXAxis(ANALOG_IDLE_VALUE);
              }
      */


      /*
              // Right analog is the hat switch
              if (psx2.getRightAnalog(x, y)) {    // [0 ... 255]
                // We flip coordinates to avoid having to invert them in atan2()
                int8_t rx = ANALOG_IDLE_VALUE - x - 1;  // [127 ... -128]
                rx = deadify(rx, ANALOG_DEAD_ZONE);

                int8_t ry = ANALOG_IDLE_VALUE - y - 1;
                ry = deadify(ry, ANALOG_DEAD_ZONE);

                if (rx == 0 && ry == 0) {
                  usbStick2->setHatSwitch(0, JOYSTICK_HATSWITCH_RELEASE);
                } else {
                  float angle = atan2(ry, rx) + 2 * PI - PI / 2;
                  uint16_t intAngle = ((uint16_t)(toDegrees(angle) + 0.5)) % 360;
                  usbStick2->setHatSwitch(0, intAngle);
                }
              }
      */

      // All done, send data for real!
      usbStick2->sendState();
    }
  } else {
    initController2();
    if (haveController2) { // if controller is hotplugged, reset the arduino
      resetFunc();
    }
  }


  //  }
















}
