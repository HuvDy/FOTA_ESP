# ESP32 FOTA (Firmware Over-The-Air) Project

A complete ESP32 FOTA implementation with a modern web interface for uploading firmware updates wirelessly.

## Features

- **Modern Web Interface**: Beautiful HTML/CSS interface with responsive design
- **Secure Authentication**: Username/password protection for firmware updates
- **Real-time Progress**: Upload progress tracking with visual feedback
- **Device Monitoring**: Live device status including memory, WiFi signal, uptime
- **File Validation**: Automatic .bin file format checking
- **Error Handling**: Comprehensive error management and user feedback
- **Mobile Responsive**: Works on desktop, tablet, and mobile devices
- **mDNS Support**: Access via esp32-fota.local hostname

## Hardware Requirements

- ESP32 Development Board (any variant)
- WiFi Network
- Micro USB cable for initial programming
- Computer with Arduino IDE

## Software Requirements

- Arduino IDE 1.8.13 or newer
- ESP32 Board Package for Arduino IDE
- Built-in libraries (WiFi, WebServer, Update, ESPmDNS)

## Installation & Setup

### 1. Arduino IDE Setup

1. Install Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Add ESP32 board support:
   - Go to `File > Preferences`
   - Add this URL to "Additional Boards Manager URLs": 
     ```
     https://dl.espressif.com/dl/package_esp32_index.json
     ```
   - Go to `Tools > Board > Boards Manager`
   - Search for "esp32" and install "ESP32 by Espressif Systems"

### 2. Code Configuration

1. Open the `ESP32_FOTA_Main.ino` file in Arduino IDE
2. Update your WiFi credentials:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";           // Your WiFi network name
   const char* password = "YOUR_WIFI_PASSWORD";   // Your WiFi password
   ```
3. Optional: Change authentication credentials:
   ```cpp
   const char* admin_username = "admin";    // Default: admin
   const char* admin_password = "admin123"; // Default: admin123
   ```

### 3. Upload Initial Firmware

1. Connect ESP32 to your computer via USB
2. Select your board: `Tools > Board > ESP32 Dev Module` (or your specific board)
3. Select the correct port: `Tools > Port > COM# or /dev/ttyUSB#`
4. Set partition scheme: `Tools > Partition Scheme > Default 4MB with OTA`
5. Upload the code: `Sketch > Upload`

### 4. Find Your Device

After upload, open Serial Monitor (115200 baud) to see:
```
Connected! IP address: 192.168.1.100
mDNS responder started: http://esp32-fota.local
Web server started
Ready for FOTA updates!
```

## Usage Guide

### 1. Access the Web Interface

Open your web browser and navigate to:
- IP address: `http://192.168.1.100` (replace with your device's IP)
- Or hostname: `http://esp32-fota.local`

### 2. Login

- **Username**: `admin`
- **Password**: `admin123`

### 3. Upload New Firmware

1. Click "Browse Files" or drag and drop a `.bin` file
2. Only `.bin` files are accepted
3. Click "Upload Firmware"
4. Monitor progress bar
5. Device will restart automatically after successful upload

### 4. Generate .bin Files

To create firmware files for OTA updates:

1. Write your new Arduino sketch
2. Include the FOTA code in every sketch to maintain OTA capability
3. Go to `Sketch > Export compiled Binary`
4. Find the `.bin` file in your sketch folder
5. Use this `.bin` file for OTA updates

## Project Structure

```
ESP32-FOTA-Project/
├── ESP32_FOTA_Main.ino     # Main Arduino code
├── README.md               # This documentation
├── web_interface/          # Standalone web demo
│   ├── index.html         # Login page
│   ├── upload.html        # Upload interface
│   └── styles.css         # CSS styling
├── images/                # Project screenshots
└── examples/              # Example firmware files
    └── blink_example.ino  # Sample firmware with FOTA
```

## Web Interface Features

### Login Page
- Gradient background with glass-morphism effects
- Device information panel
- Form validation
- Responsive design

### Upload Page
- Drag and drop file upload
- Progress tracking with animations
- Real-time device status
- File type validation
- Error handling and success messages

### Device Status Dashboard
- IP Address and Hostname
- Free Heap Memory
- Flash Storage Information
- Device Uptime
- WiFi Signal Strength (RSSI)
- Auto-refreshing status updates

## Security Considerations

1. **Change Default Credentials**: Always change the default admin password
2. **Network Security**: Use on trusted networks only
3. **HTTPS**: Consider adding SSL/TLS for production use
4. **Access Control**: Implement IP filtering if needed
5. **Firmware Validation**: Add digital signature verification for critical applications

## Troubleshooting

### Common Issues

1. **Can't connect to WiFi**
   - Check SSID and password
   - Ensure 2.4GHz network (ESP32 doesn't support 5GHz)
   - Check signal strength

2. **Upload fails at certain percentage**
   - Disable watchdog timer if using custom timers
   - Ensure stable power supply
   - Check available flash space

3. **mDNS not working**
   - Some networks block mDNS
   - Use IP address instead
   - Check firewall settings

4. **Out of memory errors**
   - Choose appropriate partition scheme
   - Optimize code to reduce memory usage
   - Monitor free heap regularly

### Debug Steps

1. Enable verbose output: `Tools > Core Debug Level > Verbose`
2. Monitor Serial output during operation
3. Check free heap before and after operations
4. Verify partition table allocation

## Advanced Features

### Custom Styling
Modify the CSS in the HTML strings to match your brand:
```css
background: linear-gradient(135deg, #YOUR_COLOR1 0%, #YOUR_COLOR2 100%);
```

### Additional Security
Add IP filtering:
```cpp
IPAddress allowedIP(192, 168, 1, 50);
if (server.client().remoteIP() != allowedIP) {
    server.send(403, "text/plain", "Access Denied");
    return;
}
```

### Firmware Validation
Add MD5 checksum validation:
```cpp
String expectedMD5 = "your_firmware_md5_hash";
if (Update.md5String() != expectedMD5) {
    Update.abort();
}
```

## Performance Optimization

1. **Memory Management**
   - Use PROGMEM for large strings
   - Free unused variables
   - Monitor heap fragmentation

2. **Upload Speed**
   - Use higher baud rates
   - Optimize WiFi settings
   - Reduce concurrent operations

3. **Web Interface**
   - Compress CSS/JS
   - Cache static resources
   - Minimize DOM updates

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

## License

This project is open source and available under the MIT License.

## Support

For issues and questions:
1. Check the troubleshooting section
2. Review ESP32 OTA documentation
3. Search existing GitHub issues
4. Create a new issue with detailed information

## Version History

- **v1.0.0**: Initial release with basic FOTA functionality
- **v1.1.0**: Added modern web interface
- **v1.2.0**: Enhanced security and error handling
- **v1.3.0**: Mobile responsive design and status dashboard

## Credits

- ESP32 OTA examples from Espressif
- Modern CSS design patterns
- Community contributions and feedback

---

**⚠️ Important**: Always test firmware updates on development devices before deploying to production systems. Keep backup firmware files and recovery procedures ready.
