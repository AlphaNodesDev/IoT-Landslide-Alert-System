# Cordova Setup for Landslide Detection App

## Prerequisites

1. Install Cordova globally:
```bash
npm install -g cordova
```

2. Install Android Studio (for Android builds)

## Setup Steps

### 1. Create Cordova Project
```bash
cordova create landslide-app com.landslide.detection "LandSlide Detection"
cd landslide-app
```

### 2. Add Platforms
```bash
cordova platform add android
# For iOS (Mac only):
cordova platform add ios
```

### 3. Install Required Plugins
```bash
# Background mode - keeps app running
cordova plugin add cordova-plugin-background-mode

# Local notifications - shows alerts when app is in background
cordova plugin add cordova-plugin-local-notification

# Media - plays alarm sound
cordova plugin add cordova-plugin-media

# File access - for alarm.mp3 path
cordova plugin add cordova-plugin-file

# Status bar customization
cordova plugin add cordova-plugin-statusbar

# Splash screen
cordova plugin add cordova-plugin-splashscreen

# Device info
cordova plugin add cordova-plugin-device
```

### 4. Build React App
In your Lovable project directory:
```bash
npm run build
```

### 5. Copy Build Output to Cordova
```bash
# Clear existing www folder
rm -rf www/*

# Copy React build output
cp -r dist/* www/

# Copy alarm sound
cp alarm.mp3 www/

# Copy icon and splash
cp icon.png www/
cp splash.png www/
```

### 6. Update index.html
After copying, edit `www/index.html` to add Cordova scripts:

Add before closing `</head>`:
```html
<script src="cordova.js"></script>
<script src="https://www.gstatic.com/firebasejs/10.7.0/firebase-app-compat.js"></script>
<script src="https://www.gstatic.com/firebasejs/10.7.0/firebase-database-compat.js"></script>
<script src="cordova-init.js"></script>
```

### 7. Copy Config
Replace `config.xml` with `cordova-config.xml`:
```bash
cp www/cordova-config.xml config.xml
```

### 8. Build APK
```bash
# Debug build
cordova build android

# Release build (requires signing)
cordova build android --release
```

### 9. Run on Device
```bash
# Run on connected device
cordova run android

# Run on emulator
cordova emulate android
```

## File Structure
```
landslide-app/
├── config.xml              # Cordova config (use cordova-config.xml)
├── www/
│   ├── index.html          # React app entry (add cordova scripts)
│   ├── assets/             # React build assets
│   ├── cordova-init.js     # Cordova initialization
│   ├── alarm.mp3           # Alarm sound file
│   ├── icon.png            # App icon (512x512)
│   └── splash.png          # Splash screen (1280x1920)
├── platforms/
│   ├── android/
│   └── ios/
└── plugins/
```

## Important Notes

### Background Notifications
- The app uses `cordova-plugin-background-mode` to keep running
- When landslide is detected, it shows a system notification with sound
- Tapping the notification opens the app

### Alarm Sound
- Place `alarm.mp3` in the `www/` folder
- The plugin will play it even when app is in background

### Battery Optimization
- On some Android devices, you need to disable battery optimization for the app
- Go to Settings > Apps > LandSlide Detection > Battery > Unrestricted

### Android 13+ Notification Permission
- The app will request notification permission on first launch
- Users must grant permission for background alerts to work

## Troubleshooting

### Notifications not showing
1. Check notification permissions in device settings
2. Ensure battery optimization is disabled
3. Check if background mode is enabled in app settings

### Sound not playing in background
1. Verify alarm.mp3 is in www/ folder
2. Check Media plugin is installed correctly
3. Some devices require "Allow notification sounds" permission

### Firebase not connecting
1. Check internet permission in AndroidManifest.xml
2. Verify Firebase config matches your project
3. Check allow-navigation rules in config.xml
