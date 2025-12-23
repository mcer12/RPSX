# RPSX - Drop-in replacement for PSX motherboard

RPSX Project is a zero compromise drop-in replacement for Playstation One Slim (PSX) motherboard, the "R" stands for Raspberry Pi (CM4). The aim being to preserve the look and feel of the original but with every modern need satisfied. That means working front panel dualshock connectors, that means working DVD drive and it also means HDMI, USB-C and other stuff.

![alt text](https://raw.githubusercontent.com/mcer12/RPSX/refs/heads/main/Images/board.jpg)

![alt text](https://raw.githubusercontent.com/mcer12/RPSX/refs/heads/main/Images/render.png)

## Key features

- **Raspberry Pi**: Powered by Raspberry Pi CM4
- **WiFi**: Wifi enabled via CM4 builtin antnna or an optional external sticky antenna for improved throughput.
- **HDMI**: Full-HD HDMI output with sound and CEC.
- **USB-C**: Two USB-C connectors on the rear panel
- **Front panel controller ports (optional)**: Arduino Micro can be used to add native support for the original PSX controller
- **Working DVD drive (optional)**: With a bit of work, you can seamlessly integrate laptop DVD drive that will look and work like the original CD drive.
- **Silent**: CM4 is cooled passively via heatsink. No fans.
- **Status LED**: There's a traditional washed-out green led, replicating the original feel. But you can disable it and use a secondary WS2812 RGB LED.

## Tools, special requirements
- **PCB stacking**: You need to select specific PCB stacking, otherwise you're going to have issues with HDMI / USB 
- **Dremmel / box cutter**: You will need to do some adjustments on the enclosure to make space for the CM4 and for the rear connectors. If you want to add DVD drive, you will need to cut some more at the top.
- **Heat gun**: You will need the front connectors from the original board. You can try to desolder them by hand or you can go with a heat gun



## Images:

![alt text](https://raw.githubusercontent.com/mcer12/AnalogNixieClock/refs/heads/main/images/screenshot.png)  

![alt text](https://raw.githubusercontent.com/mcer12/AnalogNixieClock/refs/heads/main/images/1.jpg)  

![alt text](https://raw.githubusercontent.com/mcer12/AnalogNixieClock/refs/heads/main/images/4.jpg)  


## License:
GPL-3.0 License