# Don't Be Tardy!
A tangible notification system that uses servo horn movement to indicate how soon the next chosen MTA bus is arriving at a given stop.

![Mini bus stop with running girl next to it](./media/preview.gif)

## Required Components
- ESP32
- SG90 servo motor
- 3x M-F jumper wires
- access to a 3D printer + filament
## Recreation
These instructions assume that the user already has the Arduino IDE installed, Processing installed, and the required hardware components.
1. Clone this repository by either clicking the download icon or with git clone `https://github.com/grace-cai08/dont-be-tardy.git`
2. Connect the SG90's GND (typically brown) to any GND pin on the ESP32.
3. Connect the SG90's 5V (typically red) to any 5V pin on the ESP32.
4. Connect the SG90's Signal/PWM (typically orange) to Pin 27 on the ESP32.
5. Obtain a free MTA API key from [this link](https://register.developer.obanyc.com/). You will likely receive it within 30 minutes of filling out the form.
6. Open `dont-be-tardy.ino`.
7. Enter your local WiFi network name at line 14.
8. Paste your MTA API key at line 73.
9. Run the sketch and don't be tardy!

Printing the custom enclosure:
1. Download `custom-enclosure.stl` and `custom-servo.stl` from the `3d-models` folder.
2. Upload them to any 3D printing and slicer software. (I used Ultimaker Cura)
3. `custom-servo` can be printed as-is. Make sure that its flat face (the face that isn't going to be facing the servo motor) is on the bottom.
4. `custom-enclosure.stl` requires supports, so turn that on prior to printing.
## Customization
Not everyone takes the Northbound M4 at the Columbus Ave/Cathedral Pkwy station every day. Here is how to customize the system to display transit information for any MTA bus line:
1. If you don't already know the stopcode of your given stop, go to [https://bustime.mta.info/](https://bustime.mta.info/). Search any stop either by name or by bus line, and copy the number next to `Stopcode`.
2. Paste that number after `"&MonitoringRef="` at line 74. Delete the original number that was there.
3. If your stop services more than one direction, indicate the one you would like to receive notifications for after `"&DirectionRef="` at line 75. `0` filters for northbound, and `1` filters for southbound.

For more information see the MTA Bus Time API's [Stop Monitoring page](https://bustime.mta.info/developers/siri/stop-monitoring/).
