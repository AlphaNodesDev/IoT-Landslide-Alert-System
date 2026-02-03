# **Landslide Detection System (IoT + ESP8266 + Cordova App)**

A complete IoT-powered **Landslide Detection System** integrating:

- **ESP8266 module** with soil-moisture, vibration, tilt sensors  
- **Cordova-based Android application**  
- **Landslide Companion Web Frontend** (build → dist → Cordova www)  
- **Firebase Realtime Database** for alerts & monitoring  
- Real-time risk estimation & warning triggers  

Firebase credentials are **removed** for security.

---

# 📁 Repository Structure

```
/ESP8266/
    firmware.ino

/landslide-companion-main/
    src/lib/firebase.ts
    dist/

/app/
    www/
    config.xml
    package.json

/config/
    firebaseConfig.json   (optional external config)
```

---

# 🔥 Firebase Configuration

Edit:

```
landslide-companion-main/src/lib/firebase.ts
```

Fill:

```ts
const firebaseConfig = {
  apiKey: "",
  authDomain: "",
  databaseURL: "",
  projectId: "",
  storageBucket: "",
  messagingSenderId: "",
  appId: "",
  measurementId: ""
};

export default firebaseConfig;
```

---

# 🏗️ Build the Landslide Companion App

Inside:

```
landslide-companion-main/
```

Run:

```
npm install
npm run build
```

Copy output:

```
dist/ → app/www/
```

---

# 📱 Cordova App Setup

Inside `/app`:

```
npm install
cordova platform add android
cordova build android
```

APK is located at:

```
app/platforms/android/app/build/outputs/apk/
```

---

# ⚙️ How Cordova Works Here

1. Build the web UI (`npm run build`)  
2. Copy `dist` → `app/www`  
3. Cordova wraps it into a native Android WebView  
4. App connects to Firebase in real time  
5. ESP8266 sends sensor alerts → Firebase → App  

---

# 📡 ESP8266 Firmware Configuration

Edit:

```
ESP8266/firmware.ino
```

Set:

```cpp
#define WIFI_SSID "YOUR_WIFI"
#define WIFI_PASSWORD "YOUR_PASSWORD"
#define API_KEY "YOUR_FIREBASE_API_KEY"
#define DATABASE_URL "https://YOUR_PROJECT.firebaseio.com/"
```

---

# 🔄 Updating the Project

### Update UI  
```
npm run build
copy dist/ → app/www/
```

### Update Firebase credentials  
Edit:
```
src/lib/firebase.ts
```
Rebuild.

---



# 🧪 Testing Checklist

| Component | Test |
|----------|------|
| ESP8266 | Sensor values visible |
| Firebase | Data updates |
| UI | Built correctly |
| Cordova App | Reads live values |
| Alerts | Trigger correctly |

---

# 📜 License
Educational & academic usage permitted.
