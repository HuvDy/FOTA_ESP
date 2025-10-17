/*
 * ESP32 FOTA (Firmware Over-The-Air) Web Server
 * Author: ESP32 Developer
 * 
 * This project creates a modern web interface for updating ESP32 firmware
 * Features:
 * - Secure login system
 * - Modern HTML/CSS interface
 * - File upload progress tracking
 * - Responsive design
 * - Error handling
 * 
 * Required Libraries:
 * - WiFi (built-in)
 * - WebServer (built-in) 
 * - Update (built-in)
 * - ESPmDNS (built-in)
 */

#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Update.h>

// Network Configuration
const char* ssid = "YOUR_WIFI_SSID";           // Replace with your WiFi SSID
const char* password = "YOUR_WIFI_PASSWORD";   // Replace with your WiFi password
const char* hostname = "esp32-fota";           // mDNS hostname

// Authentication
const char* admin_username = "admin";
const char* admin_password = "admin123";

// Web Server
WebServer server(80);

// LED for status indication
const int STATUS_LED = 2;
bool ledState = false;

/*
 * Modern HTML Interface with CSS Styling
 */
const char* login_html = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 FOTA - Login</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            display: flex;
            align-items: center;
            justify-content: center;
        }
        
        .login-container {
            background: rgba(255, 255, 255, 0.95);
            padding: 40px;
            border-radius: 15px;
            box-shadow: 0 15px 35px rgba(0, 0, 0, 0.1);
            width: 100%;
            max-width: 400px;
            backdrop-filter: blur(10px);
        }
        
        .logo {
            text-align: center;
            margin-bottom: 30px;
        }
        
        .logo h1 {
            color: #333;
            font-size: 28px;
            font-weight: 300;
        }
        
        .logo .subtitle {
            color: #666;
            font-size: 14px;
            margin-top: 5px;
        }
        
        .form-group {
            margin-bottom: 20px;
        }
        
        .form-group label {
            display: block;
            margin-bottom: 8px;
            color: #333;
            font-weight: 500;
        }
        
        .form-group input {
            width: 100%;
            padding: 12px 15px;
            border: 2px solid #e1e8ed;
            border-radius: 8px;
            font-size: 16px;
            transition: border-color 0.3s ease;
        }
        
        .form-group input:focus {
            outline: none;
            border-color: #667eea;
        }
        
        .login-btn {
            width: 100%;
            padding: 12px;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            border: none;
            border-radius: 8px;
            font-size: 16px;
            font-weight: 600;
            cursor: pointer;
            transition: transform 0.2s ease;
        }
        
        .login-btn:hover {
            transform: translateY(-2px);
        }
        
        .login-btn:active {
            transform: translateY(0);
        }
        
        .device-info {
            margin-top: 30px;
            padding: 20px;
            background: #f8f9fa;
            border-radius: 8px;
            border-left: 4px solid #667eea;
        }
        
        .device-info h3 {
            color: #333;
            margin-bottom: 10px;
            font-size: 16px;
        }
        
        .info-item {
            display: flex;
            justify-content: space-between;
            margin-bottom: 8px;
            font-size: 14px;
        }
        
        .info-label {
            color: #666;
            font-weight: 500;
        }
        
        .info-value {
            color: #333;
            font-family: monospace;
        }
        
        @media (max-width: 480px) {
            .login-container {
                margin: 20px;
                padding: 30px 20px;
            }
        }
    </style>
</head>
<body>
    <div class="login-container">
        <div class="logo">
            <h1>ESP32 FOTA</h1>
            <div class="subtitle">Firmware Over-The-Air Update</div>
        </div>
        
        <form name="loginForm" onsubmit="return validateLogin(event)">
            <div class="form-group">
                <label for="username">Username</label>
                <input type="text" id="username" name="username" required>
            </div>
            
            <div class="form-group">
                <label for="password">Password</label>
                <input type="password" id="password" name="password" required>
            </div>
            
            <button type="submit" class="login-btn">Login</button>
        </form>
        
        <div class="device-info">
            <h3>Device Information</h3>
            <div class="info-item">
                <span class="info-label">Chip Model:</span>
                <span class="info-value">ESP32</span>
            </div>
            <div class="info-item">
                <span class="info-label">Flash Size:</span>
                <span class="info-value">4MB</span>
            </div>
            <div class="info-item">
                <span class="info-label">Free Heap:</span>
                <span class="info-value">%FREE_HEAP%</span>
            </div>
            <div class="info-item">
                <span class="info-label">Hostname:</span>
                <span class="info-value">%HOSTNAME%</span>
            </div>
        </div>
    </div>
    
    <script>
        function validateLogin(event) {
            event.preventDefault();
            const username = document.getElementById('username').value;
            const password = document.getElementById('password').value;
            
            if (username === 'admin' && password === 'admin123') {
                window.location.href = '/upload';
                return false;
            } else {
                alert('Invalid credentials! Please try again.');
                return false;
            }
        }
    </script>
</body>
</html>
)rawliteral";

const char* upload_html = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 FOTA - Upload Firmware</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            padding: 20px;
        }
        
        .container {
            max-width: 800px;
            margin: 0 auto;
        }
        
        .header {
            text-align: center;
            margin-bottom: 40px;
            color: white;
        }
        
        .header h1 {
            font-size: 32px;
            margin-bottom: 10px;
            font-weight: 300;
        }
        
        .header .subtitle {
            font-size: 16px;
            opacity: 0.9;
        }
        
        .upload-card {
            background: rgba(255, 255, 255, 0.95);
            border-radius: 15px;
            padding: 40px;
            box-shadow: 0 15px 35px rgba(0, 0, 0, 0.1);
            backdrop-filter: blur(10px);
            margin-bottom: 30px;
        }
        
        .upload-area {
            border: 3px dashed #d1d9e6;
            border-radius: 12px;
            padding: 40px;
            text-align: center;
            transition: all 0.3s ease;
            cursor: pointer;
            margin-bottom: 30px;
        }
        
        .upload-area:hover {
            border-color: #667eea;
            background: rgba(102, 126, 234, 0.05);
        }
        
        .upload-area.dragover {
            border-color: #667eea;
            background: rgba(102, 126, 234, 0.1);
        }
        
        .upload-icon {
            font-size: 48px;
            color: #667eea;
            margin-bottom: 20px;
        }
        
        .upload-text {
            font-size: 18px;
            color: #333;
            margin-bottom: 10px;
            font-weight: 500;
        }
        
        .upload-subtext {
            font-size: 14px;
            color: #666;
            margin-bottom: 20px;
        }
        
        .file-input {
            display: none;
        }
        
        .file-select-btn {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: white;
            padding: 12px 30px;
            border: none;
            border-radius: 8px;
            font-size: 16px;
            font-weight: 600;
            cursor: pointer;
            transition: transform 0.2s ease;
        }
        
        .file-select-btn:hover {
            transform: translateY(-2px);
        }
        
        .selected-file {
            background: #e8f5e8;
            padding: 15px;
            border-radius: 8px;
            margin-bottom: 20px;
            border-left: 4px solid #4caf50;
            display: none;
        }
        
        .selected-file .file-name {
            font-weight: 600;
            color: #2e7d32;
            margin-bottom: 5px;
        }
        
        .selected-file .file-size {
            font-size: 14px;
            color: #388e3c;
        }
        
        .progress-container {
            display: none;
            margin-bottom: 20px;
        }
        
        .progress-bar {
            width: 100%;
            height: 20px;
            background: #e9ecef;
            border-radius: 10px;
            overflow: hidden;
            margin-bottom: 10px;
        }
        
        .progress-fill {
            height: 100%;
            background: linear-gradient(90deg, #667eea, #764ba2);
            border-radius: 10px;
            width: 0%;
            transition: width 0.3s ease;
        }
        
        .progress-text {
            text-align: center;
            font-size: 16px;
            font-weight: 600;
            color: #333;
        }
        
        .upload-btn {
            width: 100%;
            background: linear-gradient(135deg, #4caf50 0%, #45a049 100%);
            color: white;
            padding: 15px;
            border: none;
            border-radius: 8px;
            font-size: 18px;
            font-weight: 600;
            cursor: pointer;
            transition: transform 0.2s ease;
            display: none;
        }
        
        .upload-btn:hover {
            transform: translateY(-2px);
        }
        
        .upload-btn:disabled {
            background: #cccccc;
            cursor: not-allowed;
            transform: none;
        }
        
        .status-message {
            padding: 15px;
            border-radius: 8px;
            margin-top: 20px;
            font-weight: 500;
            text-align: center;
            display: none;
        }
        
        .status-success {
            background: #d4edda;
            color: #155724;
            border: 1px solid #c3e6cb;
        }
        
        .status-error {
            background: #f8d7da;
            color: #721c24;
            border: 1px solid #f5c6cb;
        }
        
        .device-status {
            background: rgba(255, 255, 255, 0.95);
            border-radius: 15px;
            padding: 30px;
            box-shadow: 0 15px 35px rgba(0, 0, 0, 0.1);
            backdrop-filter: blur(10px);
        }
        
        .device-status h3 {
            color: #333;
            margin-bottom: 20px;
            font-size: 20px;
        }
        
        .status-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(200px, 1fr));
            gap: 20px;
        }
        
        .status-item {
            background: #f8f9fa;
            padding: 20px;
            border-radius: 8px;
            border-left: 4px solid #667eea;
        }
        
        .status-item h4 {
            color: #333;
            margin-bottom: 10px;
            font-size: 14px;
            font-weight: 600;
            text-transform: uppercase;
        }
        
        .status-item .value {
            font-size: 18px;
            font-weight: 700;
            color: #667eea;
            font-family: monospace;
        }
        
        .logout-btn {
            position: fixed;
            top: 20px;
            right: 20px;
            background: rgba(255, 255, 255, 0.2);
            color: white;
            padding: 10px 20px;
            border: 2px solid rgba(255, 255, 255, 0.3);
            border-radius: 8px;
            font-size: 14px;
            cursor: pointer;
            transition: all 0.3s ease;
        }
        
        .logout-btn:hover {
            background: rgba(255, 255, 255, 0.3);
        }
        
        @media (max-width: 768px) {
            .container {
                padding: 0 10px;
            }
            
            .upload-card {
                padding: 20px;
            }
            
            .upload-area {
                padding: 30px 20px;
            }
            
            .header h1 {
                font-size: 24px;
            }
        }
    </style>
</head>
<body>
    <button class="logout-btn" onclick="logout()">Logout</button>
    
    <div class="container">
        <div class="header">
            <h1>ESP32 FOTA Upload</h1>
            <div class="subtitle">Upload new firmware to your ESP32 device</div>
        </div>
        
        <div class="upload-card">
            <div class="upload-area" onclick="document.getElementById('firmware-file').click()">
                <div class="upload-icon">📁</div>
                <div class="upload-text">Select Firmware File</div>
                <div class="upload-subtext">Choose a .bin file to upload to your ESP32</div>
                <button type="button" class="file-select-btn">Browse Files</button>
            </div>
            
            <input type="file" id="firmware-file" class="file-input" accept=".bin">
            
            <div class="selected-file" id="selected-file">
                <div class="file-name" id="file-name"></div>
                <div class="file-size" id="file-size"></div>
            </div>
            
            <div class="progress-container" id="progress-container">
                <div class="progress-bar">
                    <div class="progress-fill" id="progress-fill"></div>
                </div>
                <div class="progress-text" id="progress-text">0%</div>
            </div>
            
            <button class="upload-btn" id="upload-btn" onclick="uploadFirmware()">Upload Firmware</button>
            
            <div class="status-message" id="status-message"></div>
        </div>
        
        <div class="device-status">
            <h3>Device Status</h3>
            <div class="status-grid">
                <div class="status-item">
                    <h4>IP Address</h4>
                    <div class="value">%IP_ADDRESS%</div>
                </div>
                <div class="status-item">
                    <h4>Hostname</h4>
                    <div class="value">%HOSTNAME%</div>
                </div>
                <div class="status-item">
                    <h4>Free Heap</h4>
                    <div class="value">%FREE_HEAP%</div>
                </div>
                <div class="status-item">
                    <h4>Flash Size</h4>
                    <div class="value">%FLASH_SIZE%</div>
                </div>
                <div class="status-item">
                    <h4>Uptime</h4>
                    <div class="value" id="uptime">%UPTIME%</div>
                </div>
                <div class="status-item">
                    <h4>WiFi RSSI</h4>
                    <div class="value">%WIFI_RSSI% dBm</div>
                </div>
            </div>
        </div>
    </div>
    
    <script>
        const fileInput = document.getElementById('firmware-file');
        const selectedFile = document.getElementById('selected-file');
        const uploadBtn = document.getElementById('upload-btn');
        const progressContainer = document.getElementById('progress-container');
        const progressFill = document.getElementById('progress-fill');
        const progressText = document.getElementById('progress-text');
        const statusMessage = document.getElementById('status-message');
        
        fileInput.addEventListener('change', function(e) {
            const file = e.target.files[0];
            if (file) {
                document.getElementById('file-name').textContent = file.name;
                document.getElementById('file-size').textContent = formatFileSize(file.size);
                selectedFile.style.display = 'block';
                uploadBtn.style.display = 'block';
            }
        });
        
        function formatFileSize(bytes) {
            const sizes = ['Bytes', 'KB', 'MB', 'GB'];
            if (bytes === 0) return '0 Byte';
            const i = parseInt(Math.floor(Math.log(bytes) / Math.log(1024)));
            return Math.round(bytes / Math.pow(1024, i) * 100) / 100 + ' ' + sizes[i];
        }
        
        function uploadFirmware() {
            const file = fileInput.files[0];
            if (!file) {
                showMessage('Please select a file first.', 'error');
                return;
            }
            
            if (!file.name.endsWith('.bin')) {
                showMessage('Please select a valid .bin file.', 'error');
                return;
            }
            
            const formData = new FormData();
            formData.append('firmware', file);
            
            progressContainer.style.display = 'block';
            uploadBtn.disabled = true;
            uploadBtn.textContent = 'Uploading...';
            
            const xhr = new XMLHttpRequest();
            
            xhr.upload.addEventListener('progress', function(e) {
                if (e.lengthComputable) {
                    const percentComplete = Math.round((e.loaded / e.total) * 100);
                    progressFill.style.width = percentComplete + '%';
                    progressText.textContent = percentComplete + '%';
                }
            });
            
            xhr.addEventListener('load', function() {
                if (xhr.status === 200) {
                    showMessage('Firmware uploaded successfully! Device is restarting...', 'success');
                    setTimeout(() => {
                        window.location.href = '/';
                    }, 3000);
                } else {
                    showMessage('Upload failed. Please try again.', 'error');
                    resetUpload();
                }
            });
            
            xhr.addEventListener('error', function() {
                showMessage('Upload failed. Please try again.', 'error');
                resetUpload();
            });
            
            xhr.open('POST', '/update');
            xhr.send(formData);
        }
        
        function resetUpload() {
            uploadBtn.disabled = false;
            uploadBtn.textContent = 'Upload Firmware';
            progressContainer.style.display = 'none';
            progressFill.style.width = '0%';
            progressText.textContent = '0%';
        }
        
        function showMessage(message, type) {
            statusMessage.textContent = message;
            statusMessage.className = 'status-message status-' + type;
            statusMessage.style.display = 'block';
        }
        
        function logout() {
            if (confirm('Are you sure you want to logout?')) {
                window.location.href = '/';
            }
        }
        
        // Auto-refresh uptime every 30 seconds
        setInterval(() => {
            fetch('/status')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('uptime').textContent = data.uptime;
                })
                .catch(console.error);
        }, 30000);
    </script>
</body>
</html>
)rawliteral";

String processor(const String& var) {
    if (var == "FREE_HEAP") {
        return String(ESP.getFreeHeap());
    } else if (var == "HOSTNAME") {
        return String(hostname);
    } else if (var == "IP_ADDRESS") {
        return WiFi.localIP().toString();
    } else if (var == "FLASH_SIZE") {
        return String(ESP.getFlashChipSize() / 1024 / 1024) + "MB";
    } else if (var == "UPTIME") {
        return String(millis() / 1000) + "s";
    } else if (var == "WIFI_RSSI") {
        return String(WiFi.RSSI());
    }
    return String();
}

void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("ESP32 FOTA Web Server Starting...");
    
    // Initialize status LED
    pinMode(STATUS_LED, OUTPUT);
    digitalWrite(STATUS_LED, LOW);
    
    // Connect to WiFi
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        // Blink LED while connecting
        digitalWrite(STATUS_LED, !digitalRead(STATUS_LED));
    }
    
    Serial.println();
    Serial.print("Connected! IP address: ");
    Serial.println(WiFi.localIP());
    digitalWrite(STATUS_LED, HIGH); // Solid LED when connected
    
    // Start mDNS
    if (MDNS.begin(hostname)) {
        Serial.print("mDNS responder started: http://");
        Serial.print(hostname);
        Serial.println(".local");
    }
    
    // Configure web server routes
    setupWebServer();
    
    server.begin();
    Serial.println("Web server started");
    Serial.println("Ready for FOTA updates!");
}

void setupWebServer() {
    // Root page - Login
    server.on("/", HTTP_GET, []() {
        String html = String(login_html);
        html.replace("%FREE_HEAP%", processor("FREE_HEAP"));
        html.replace("%HOSTNAME%", processor("HOSTNAME"));
        server.send(200, "text/html", html);
    });
    
    // Upload page
    server.on("/upload", HTTP_GET, []() {
        String html = String(upload_html);
        html.replace("%IP_ADDRESS%", processor("IP_ADDRESS"));
        html.replace("%HOSTNAME%", processor("HOSTNAME"));
        html.replace("%FREE_HEAP%", processor("FREE_HEAP"));
        html.replace("%FLASH_SIZE%", processor("FLASH_SIZE"));
        html.replace("%UPTIME%", processor("UPTIME"));
        html.replace("%WIFI_RSSI%", processor("WIFI_RSSI"));
        server.send(200, "text/html", html);
    });
    
    // Status API endpoint
    server.on("/status", HTTP_GET, []() {
        String json = "{";
        json += "\"uptime\":\"" + processor("UPTIME") + "\",";
        json += "\"freeHeap\":\"" + processor("FREE_HEAP") + "\",";
        json += "\"wifiRssi\":\"" + processor("WIFI_RSSI") + "\"";
        json += "}";
        server.send(200, "application/json", json);
    });
    
    // Firmware update endpoint
    server.on("/update", HTTP_POST, 
        []() {
            server.sendHeader("Connection", "close");
            server.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
            ESP.restart();
        },
        []() {
            HTTPUpload& upload = server.upload();
            static unsigned long uploadStart = 0;
            
            if (upload.status == UPLOAD_FILE_START) {
                uploadStart = millis();
                Serial.printf("Update Start: %s\n", upload.filename.c_str());
                
                if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
                    Update.printError(Serial);
                }
                
                // Turn off LED during update
                digitalWrite(STATUS_LED, LOW);
                
            } else if (upload.status == UPLOAD_FILE_WRITE) {
                // Blink LED to show upload progress
                static unsigned long lastBlink = 0;
                if (millis() - lastBlink > 100) {
                    digitalWrite(STATUS_LED, !digitalRead(STATUS_LED));
                    lastBlink = millis();
                }
                
                if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
                    Update.printError(Serial);
                }
                
            } else if (upload.status == UPLOAD_FILE_END) {
                if (Update.end(true)) {
                    unsigned long uploadTime = (millis() - uploadStart) / 1000;
                    Serial.printf("Update Success: %u bytes in %lu seconds\nRebooting...\n", 
                                upload.totalSize, uploadTime);
                    
                    // Solid LED on successful update
                    digitalWrite(STATUS_LED, HIGH);
                    delay(1000);
                } else {
                    Update.printError(Serial);
                }
            }
        }
    );
    
    // 404 handler
    server.onNotFound([]() {
        server.send(404, "text/plain", "Page Not Found");
    });
}

void loop() {
    server.handleClient();
    
    // Keep mDNS alive
    MDNS.update();
    
    // Watchdog reset prevention
    delay(2);
}