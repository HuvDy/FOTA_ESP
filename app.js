// Application State
let appState = {
    isLoggedIn: false,
    selectedFile: null,
    uploadProgress: 0,
    deviceStatus: {
        ip: '192.168.1.100',
        hostname: 'esp32-fota',
        freeHeap: 245760,
        uptime: 3600,
        wifiRssi: -45,
        isOnline: true
    }
};

// Login credentials
const VALID_CREDENTIALS = {
    username: 'admin',
    password: 'admin123'
};

// DOM Elements
const loginPage = document.getElementById('loginPage');
const uploadPage = document.getElementById('uploadPage');
const loginForm = document.getElementById('loginForm');
const loginError = document.getElementById('loginError');
const logoutBtn = document.getElementById('logoutBtn');
const uploadArea = document.getElementById('uploadArea');
const fileInput = document.getElementById('fileInput');
const fileSelected = document.getElementById('fileSelected');
const uploadBtn = document.getElementById('uploadBtn');
const uploadProgress = document.getElementById('uploadProgress');
const uploadResult = document.getElementById('uploadResult');

// Initialize the application
document.addEventListener('DOMContentLoaded', function() {
    initializeApp();
    setupEventListeners();
    startDeviceStatusUpdates();
});

function initializeApp() {
    // Show login page by default
    showPage('login');
    
    // Check if user is already logged in (in a real app, this would check a token)
    if (appState.isLoggedIn) {
        showPage('upload');
    }
}

function setupEventListeners() {
    // Login form submission
    loginForm.addEventListener('submit', handleLogin);
    
    // Logout button
    logoutBtn.addEventListener('click', handleLogout);
    
    // File upload area
    uploadArea.addEventListener('click', () => fileInput.click());
    uploadArea.addEventListener('dragover', handleDragOver);
    uploadArea.addEventListener('dragleave', handleDragLeave);
    uploadArea.addEventListener('drop', handleDrop);
    
    // File input
    fileInput.addEventListener('change', handleFileSelect);
    
    // Upload button
    uploadBtn.addEventListener('click', handleUpload);
    
    // Remove file button
    document.getElementById('removeFile').addEventListener('click', removeSelectedFile);
    
    // Upload another file button
    document.getElementById('uploadAnother').addEventListener('click', resetUploadState);
}

// Authentication Functions
function handleLogin(event) {
    event.preventDefault();
    
    const username = document.getElementById('username').value;
    const password = document.getElementById('password').value;
    const loginBtn = document.querySelector('.login-btn');
    const btnText = loginBtn.querySelector('.btn-text');
    const btnLoader = loginBtn.querySelector('.btn-loader');
    
    // Show loading state
    btnText.classList.add('hidden');
    btnLoader.classList.remove('hidden');
    loginBtn.disabled = true;
    
    // Clear previous errors
    hideError();
    
    // Simulate login delay
    setTimeout(() => {
        if (username === VALID_CREDENTIALS.username && password === VALID_CREDENTIALS.password) {
            // Successful login
            appState.isLoggedIn = true;
            showPage('upload');
        } else {
            // Failed login
            showError('Invalid username or password. Please try again.');
        }
        
        // Reset button state
        btnText.classList.remove('hidden');
        btnLoader.classList.add('hidden');
        loginBtn.disabled = false;
    }, 1500);
}

function handleLogout() {
    appState.isLoggedIn = false;
    resetUploadState();
    showPage('login');
    
    // Clear login form
    document.getElementById('username').value = '';
    document.getElementById('password').value = '';
    hideError();
}

function showError(message) {
    loginError.textContent = message;
    loginError.classList.remove('hidden');
}

function hideError() {
    loginError.classList.add('hidden');
}

// Page Navigation
function showPage(pageName) {
    // Hide all pages
    document.querySelectorAll('.page').forEach(page => {
        page.classList.remove('active');
    });
    
    // Show requested page
    if (pageName === 'login') {
        loginPage.classList.add('active');
    } else if (pageName === 'upload') {
        uploadPage.classList.add('active');
    }
}

// File Upload Functions
function handleDragOver(event) {
    event.preventDefault();
    uploadArea.classList.add('drag-over');
}

function handleDragLeave(event) {
    event.preventDefault();
    uploadArea.classList.remove('drag-over');
}

function handleDrop(event) {
    event.preventDefault();
    uploadArea.classList.remove('drag-over');
    
    const files = event.dataTransfer.files;
    if (files.length > 0) {
        validateAndSelectFile(files[0]);
    }
}

function handleFileSelect(event) {
    const file = event.target.files[0];
    if (file) {
        validateAndSelectFile(file);
    }
}

function validateAndSelectFile(file) {
    // Check file type
    if (!file.name.toLowerCase().endsWith('.bin')) {
        alert('Please select a .bin firmware file.');
        return;
    }
    
    // Check file size (4MB limit)
    const maxSize = 4 * 1024 * 1024; // 4MB in bytes
    if (file.size > maxSize) {
        alert('File size must be less than 4MB.');
        return;
    }
    
    // File is valid, store it
    appState.selectedFile = file;
    displaySelectedFile(file);
}

function displaySelectedFile(file) {
    const fileName = document.getElementById('fileName');
    const fileSize = document.getElementById('fileSize');
    
    fileName.textContent = file.name;
    fileSize.textContent = formatFileSize(file.size);
    
    // Show file selected section
    fileSelected.classList.remove('hidden');
    uploadArea.style.display = 'none';
}

function removeSelectedFile() {
    appState.selectedFile = null;
    fileInput.value = '';
    fileSelected.classList.add('hidden');
    uploadArea.style.display = 'block';
}

function formatFileSize(bytes) {
    if (bytes === 0) return '0 Bytes';
    
    const k = 1024;
    const sizes = ['Bytes', 'KB', 'MB', 'GB'];
    const i = Math.floor(Math.log(bytes) / Math.log(k));
    
    return parseFloat((bytes / Math.pow(k, i)).toFixed(2)) + ' ' + sizes[i];
}

// Upload Process
function handleUpload() {
    if (!appState.selectedFile) {
        alert('Please select a firmware file first.');
        return;
    }
    
    // Show upload progress
    fileSelected.classList.add('hidden');
    uploadProgress.classList.remove('hidden');
    
    // Start upload simulation
    simulateUpload();
}

function simulateUpload() {
    const progressFill = document.getElementById('progressFill');
    const progressPercent = document.getElementById('progressPercent');
    const progressStatus = document.getElementById('progressStatus');
    
    let progress = 0;
    const steps = [
        { percent: 10, status: 'Connecting to device...' },
        { percent: 25, status: 'Erasing flash memory...' },
        { percent: 40, status: 'Writing firmware data...' },
        { percent: 65, status: 'Verifying firmware...' },
        { percent: 80, status: 'Updating boot loader...' },
        { percent: 95, status: 'Finalizing update...' },
        { percent: 100, status: 'Upload complete!' }
    ];
    
    let currentStep = 0;
    
    const uploadInterval = setInterval(() => {
        if (currentStep < steps.length) {
            const step = steps[currentStep];
            progress = step.percent;
            
            // Update progress bar
            progressFill.style.width = progress + '%';
            progressPercent.textContent = progress + '%';
            progressStatus.textContent = step.status;
            
            currentStep++;
            
            // Complete upload
            if (progress === 100) {
                clearInterval(uploadInterval);
                setTimeout(() => {
                    showUploadResult(true);
                }, 1000);
            }
        }
    }, 800);
}

function showUploadResult(success) {
    const resultIcon = document.getElementById('resultIcon');
    const resultMessage = document.getElementById('resultMessage');
    const uploadAnother = document.getElementById('uploadAnother');
    
    uploadProgress.classList.add('hidden');
    uploadResult.classList.remove('hidden');
    
    if (success) {
        resultIcon.textContent = '✅';
        resultIcon.className = 'result-icon success';
        resultMessage.innerHTML = '<strong>Upload Successful!</strong><br>The firmware has been updated successfully. The device will restart automatically.';
        uploadAnother.classList.remove('hidden');
        
        // Update device status to show restart
        setTimeout(() => {
            simulateDeviceRestart();
        }, 2000);
    } else {
        resultIcon.textContent = '❌';
        resultIcon.className = 'result-icon error';
        resultMessage.innerHTML = '<strong>Upload Failed!</strong><br>There was an error updating the firmware. Please try again.';
        uploadAnother.classList.remove('hidden');
    }
}

function resetUploadState() {
    // Reset all upload states
    appState.selectedFile = null;
    fileInput.value = '';
    
    // Hide all upload sections
    fileSelected.classList.add('hidden');
    uploadProgress.classList.add('hidden');
    uploadResult.classList.add('hidden');
    
    // Show upload area
    uploadArea.style.display = 'block';
    
    // Reset progress
    document.getElementById('progressFill').style.width = '0%';
    document.getElementById('progressPercent').textContent = '0%';
    document.getElementById('progressStatus').textContent = 'Preparing upload...';
}

// Device Status Updates
function startDeviceStatusUpdates() {
    // Update uptime every 5 seconds
    setInterval(() => {
        if (appState.deviceStatus.isOnline) {
            appState.deviceStatus.uptime += 5;
            updateDeviceStatusDisplay();
        }
    }, 5000);
    
    // Update free heap randomly every 10 seconds
    setInterval(() => {
        if (appState.deviceStatus.isOnline) {
            const variation = Math.random() * 10000 - 5000; // ±5KB variation
            appState.deviceStatus.freeHeap = Math.max(200000, Math.min(300000, appState.deviceStatus.freeHeap + variation));
            updateDeviceStatusDisplay();
        }
    }, 10000);
}

function updateDeviceStatusDisplay() {
    const freeHeapElement = document.getElementById('freeHeap');
    const uptimeElement = document.getElementById('uptime');
    
    if (freeHeapElement) {
        freeHeapElement.textContent = Math.floor(appState.deviceStatus.freeHeap) + ' bytes';
    }
    
    if (uptimeElement) {
        uptimeElement.textContent = formatUptime(appState.deviceStatus.uptime);
    }
}

function formatUptime(seconds) {
    const hours = Math.floor(seconds / 3600);
    const minutes = Math.floor((seconds % 3600) / 60);
    const secs = seconds % 60;
    
    if (hours > 0) {
        return `${hours}h ${minutes}m ${secs}s`;
    } else if (minutes > 0) {
        return `${minutes}m ${secs}s`;
    } else {
        return `${secs}s`;
    }
}

function simulateDeviceRestart() {
    // Simulate device going offline and coming back online
    const statusItems = document.querySelectorAll('.status-value');
    const onlineStatus = document.querySelector('.status-value.online');
    
    // Show offline status
    if (onlineStatus) {
        onlineStatus.textContent = 'Restarting...';
        onlineStatus.style.color = '#ff9800';
    }
    
    // Reset uptime after restart
    setTimeout(() => {
        appState.deviceStatus.uptime = 0;
        appState.deviceStatus.freeHeap = 245000 + Math.random() * 20000; // Random initial heap
        
        if (onlineStatus) {
            onlineStatus.textContent = 'Online';
            onlineStatus.style.color = '#4caf50';
        }
        
        updateDeviceStatusDisplay();
    }, 5000);
}

// Utility Functions
function showNotification(message, type = 'info') {
    // Simple notification system
    const notification = document.createElement('div');
    notification.className = `notification notification--${type}`;
    notification.textContent = message;
    
    // Style the notification
    notification.style.cssText = `
        position: fixed;
        top: 20px;
        right: 20px;
        background: rgba(255, 255, 255, 0.9);
        color: var(--color-slate-900);
        padding: 12px 20px;
        border-radius: 8px;
        box-shadow: 0 4px 12px rgba(0, 0, 0, 0.15);
        z-index: 1000;
        animation: slideIn 0.3s ease-out;
    `;
    
    document.body.appendChild(notification);
    
    // Remove after 3 seconds
    setTimeout(() => {
        notification.style.animation = 'slideOut 0.3s ease-in';
        setTimeout(() => {
            document.body.removeChild(notification);
        }, 300);
    }, 3000);
}

// Add notification animations to CSS dynamically
const style = document.createElement('style');
style.textContent = `
    @keyframes slideIn {
        from {
            transform: translateX(100%);
            opacity: 0;
        }
        to {
            transform: translateX(0);
            opacity: 1;
        }
    }
    
    @keyframes slideOut {
        from {
            transform: translateX(0);
            opacity: 1;
        }
        to {
            transform: translateX(100%);
            opacity: 0;
        }
    }
`;
document.head.appendChild(style);

// ESP32 Arduino Code Generator (for demonstration)
function generateArduinoCode() {
    return `
/*
  ESP32 FOTA (Firmware Over-The-Air) Update Client
  This code enables remote firmware updates via HTTP
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <Update.h>
#include <WebServer.h>
#include <SPIFFS.h>

// WiFi credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Web server on port 80
WebServer server(80);

// Update variables
bool updateInProgress = false;
size_t updateSize = 0;

void setup() {
  Serial.begin(115200);
  
  // Initialize SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS Mount Failed");
    return;
  }
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  
  // Setup web server routes
  server.on("/", HTTP_GET, handleRoot);
  server.on("/upload", HTTP_POST, handleUploadComplete, handleFileUpload);
  server.on("/status", HTTP_GET, handleStatus);
  
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  delay(10);
}

void handleRoot() {
  String html = R"(
<!DOCTYPE html>
<html>
<head>
    <title>ESP32 FOTA Update</title>
    <style>
        body { font-family: Arial, sans-serif; margin: 40px; background: #f0f0f0; }
        .container { max-width: 600px; margin: 0 auto; background: white; padding: 20px; border-radius: 8px; }
        .upload-area { border: 2px dashed #ccc; padding: 20px; text-align: center; margin: 20px 0; }
        .btn { background: #007bff; color: white; padding: 10px 20px; border: none; border-radius: 4px; cursor: pointer; }
        .btn:hover { background: #0056b3; }
        .status { margin: 10px 0; padding: 10px; background: #e9ecef; border-radius: 4px; }
    </style>
</head>
<body>
    <div class="container">
        <h1>ESP32 FOTA Update</h1>
        <div class="status">
            <h3>Device Status</h3>
            <p><strong>IP:</strong> )" + WiFi.localIP().toString() + R"(</p>
            <p><strong>Free Heap:</strong> )" + String(ESP.getFreeHeap()) + R"( bytes</p>
            <p><strong>Flash Size:</strong> )" + String(ESP.getFlashChipSize()) + R"( bytes</p>
            <p><strong>Uptime:</strong> )" + String(millis() / 1000) + R"( seconds</p>
        </div>
        
        <form method="POST" action="/upload" enctype="multipart/form-data">
            <div class="upload-area">
                <h3>Upload Firmware</h3>
                <input type="file" name="firmware" accept=".bin" required>
                <br><br>
                <button type="submit" class="btn">Upload Firmware</button>
            </div>
        </form>
    </div>
</body>
</html>
)";
  
  server.send(200, "text/html", html);
}

void handleFileUpload() {
  HTTPUpload& upload = server.upload();
  
  if (upload.status == UPLOAD_FILE_START) {
    Serial.printf("Update Start: %s\n", upload.filename.c_str());
    
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
      Update.printError(Serial);
    }
    updateInProgress = true;
    
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
      Update.printError(Serial);
    }
    updateSize += upload.currentSize;
    Serial.printf("Progress: %d bytes\n", updateSize);
    
  } else if (upload.status == UPLOAD_FILE_END) {
    if (Update.end(true)) {
      Serial.printf("Update Success: %u bytes\n", upload.totalSize);
    } else {
      Update.printError(Serial);
    }
    updateInProgress = false;
  }
}

void handleUploadComplete() {
  if (Update.hasError()) {
    server.send(500, "text/plain", "Update Failed");
  } else {
    server.send(200, "text/plain", "Update Successful! Restarting...");
    delay(1000);
    ESP.restart();
  }
}

void handleStatus() {
  String json = "{";
  json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
  json += "\"hostname\":\"esp32-fota\",";
  json += "\"free_heap\":" + String(ESP.getFreeHeap()) + ",";
  json += "\"flash_size\":" + String(ESP.getFlashChipSize()) + ",";
  json += "\"uptime\":" + String(millis() / 1000) + ",";
  json += "\"wifi_rssi\":" + String(WiFi.RSSI());
  json += "}";
  
  server.send(200, "application/json", json);
}
`;
}

// Make Arduino code available globally for demonstration
window.getArduinoCode = generateArduinoCode;

// Console log for debugging
console.log('ESP32 FOTA Web Application Initialized');
console.log('Login credentials: admin / admin123');