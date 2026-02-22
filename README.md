# Automated-Fertilizer-System
1. ESP32 to BTS7960 (Control Signals)
ESP32 Pin	BTS7960 Driver	Pin on BTS7960	Function
GPIO 18	Right Driver	RPWM	Right motor forward
GPIO 19	Right Driver	LPWM	Right motor reverse
GPIO 16	Left Driver	RPWM	Left motor forward
GPIO 17	Left Driver	LPWM	Left motor reverse
GPIO 21	(optional) Light	Connect to LED or relay	
 
🪛 2. BTS7960 Driver Power Connections
For each BTS7960 board:
BTS7960 Pin	Connect to
VCC	5V from ESP32 (logic power)
GND	ESP32 GND and Battery GND
R_EN	Connect to 5V (or tie high)
L_EN	Connect to 5V (or tie high)
R_IS / L_IS	Not used (current sense)
B+	Battery + (e.g. 12V or 24V)
B-	Battery - (GND shared with ESP32)
M+	To motor terminal 1
M-	To motor terminal 2
📝 Make sure the ESP32 GND, Battery GND, and BTS7960 GND are all connected together.
 
⚡ 3. Power Supply Guidelines
Component	Voltage	Notes
ESP32	3.3V / 5V	USB or regulated 5V
BTS7960 VCC	5V	Use 5V from ESP32 or buck converter
Motor power B+	12–24V	Depending on your motor rating
Motors	DC	Connect via M+ and M- pins
