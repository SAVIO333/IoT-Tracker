Smart Vehicle IoT Tracker
This project is a basic firmware implementation of a smart vehicle IoT tracker using the ESP32-S3 microcontroller. I developed this project using Embedded C in VS Code with the ESP-IDF framework.

The main objective is to monitor vehicle location, vehicle information and movement, and eventually send the collected data to a cloud server through a 4G module.
Tools Used
- Visual Studio Code
- ESP-IDF v5.4.5
- Embedded C
- FreeRTOS
- ESP32-S3
Current Implementation
- GPS communication using UART2 to receive raw NMEA data.
- 4G modem UART initialization and a basic AT command transmission function.
- CAN communication using the TWAI controller to receive and display raw CAN frames.
- Basic I2C initialization and read function for the MPU6050 motion sensor.
- Separate FreeRTOS tasks for GPS and CAN reception.
- Status LED control using GPIO.
GPIO Configuration
Module	Interface	GPIO pins
GPS	UART2	TX: 17, RX: 16
4G modem	UART1	TX: 4, RX: 5
CAN transceiver	TWAI	TX: 6, RX: 7
MPU6050	I2C	SDA: 21, SCL: 8
Status LED	GPIO	2


Project Structure
main/
├── main.c          # Main application and task creation
├── header.h        # Common function declarations
├── gps.c           # GPS communication
├── modem.c         # Cellular modem communication
├── vehicle_can.c   # CAN communication
├── mpu6050.c       # Motion sensor interface
└── CMakeLists.txt  # Component build configuration
How to Build
Open the project folder in VS Code and activate the ESP-IDF environment. Run the following commands in the ESP-IDF terminal:
idf.py set-target esp32s3
idf.py build
The generated firmware file is available at build/smart_vehicle.bin after a successful build.
Project Status
The firmware has been successfully compiled for ESP32-S3 using ESP-IDF v5.4.5. Since the hardware is not currently available, I have not flashed or tested the firmware on a physical board.

This is an initial firmware implementation focused on peripheral communication. The current code uses a separate GPS interface and the MPU6050 as a preliminary alternative to the proposed integrated 4G/GNSS module and BMI270 sensor. An external CAN transceiver is required for CAN bus communication.
Future Improvements
- GPS coordinate extraction from NMEA messages.
- Vehicle speed and battery data decoding using the vehicle CAN protocol.
- Modem response handling and cloud communication.
- Motion sensor configuration and crash and tamper detection.
- Bluetooth Low Energy connectivity.
- Hardware testing and integration with the proposed components.
