# SmartSprout-V1
SmartSprout V1 is an ESP8266-based automated plant irrigation system that monitors soil moisture and waters plants when dryness is detected. It uses a soil sensor, relay-controlled pump, DHT11 sensor, and Blynk app for real-time monitoring and manual control.

 SmartSprout V1

SmartSprout V1 is an ESP8266-based automated plant irrigation system that monitors soil moisture and waters plants when dryness is detected. It uses a soil sensor, relay-controlled pump, DHT11 sensor, and Blynk app for real-time monitoring and manual control.

 
 Hardware Components

- ESP8266 NodeMCU  
- Capacitive Soil Moisture Sensor  
- DHT11 Temperature & Humidity Sensor  
- Relay Module  
- DC Water Pump  
- Tubing system  



 How It Works

1. The soil moisture sensor measures soil conditions  
2. Data is converted into a moisture level  
3. If moisture drops below a threshold (~30%):  
   - The relay activates  
   - The pump turns ON  
4. Water is delivered for a fixed duration (~5 seconds)  
5. Pump turns OFF automatically  
6. Temperature and humidity are monitored using DHT11  
7. Blynk app allows remote monitoring and manual control  



 Features

- Automatic watering system  
- Real-time monitoring via Blynk  
- Manual override control  
- Simple and reliable design  


Limitations

- Reactive system (waters after soil is already dry)  
- Fixed watering duration (can overwater)  
- No fault detection  
- Supports only one plant  
- No predictive logic  



 Project Setup



 Installation & Usage

1. Connect all hardware components correctly  
2. Upload the code to ESP8266 using Arduino IDE  
3. Set up Blynk with your authentication token  
4. Power the system  
5. Monitor and control using the Blynk app  


-------------------------------------------------------------------------------------------------------------
Author

Karthik  Tiruveedula

License

This project is licensed under the MIT License.
