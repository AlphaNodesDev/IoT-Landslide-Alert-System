// Cordova initialization and background notification handler
// This file should be included in your Cordova app

(function() {
  'use strict';

  // Wait for Cordova to be ready
  document.addEventListener('deviceready', onDeviceReady, false);

  // Store for pending alerts
  let pendingAlerts = [];
  let isAppInBackground = false;
  let firebaseDatabase = null;
  let lastAlertTimestamp = Date.now();

  function onDeviceReady() {
    console.log('Cordova device ready');
    
    // Initialize Firebase
    initFirebase();
    
    // Setup background mode
    setupBackgroundMode();
    
    // Setup local notifications
    setupLocalNotifications();
    
    // Listen for app state changes
    document.addEventListener('pause', onAppPause, false);
    document.addEventListener('resume', onAppResume, false);
  }

  function initFirebase() {
    // Firebase config - same as your web app
    const firebaseConfig = {
      apiKey: "AIzaSyCpc_pa-ZHvhvpeo9w3bd1bXHL9zmhU0bE",
      authDomain: "landslide-12493.firebaseapp.com",
      databaseURL: "https://landslide-12493-default-rtdb.asia-southeast1.firebasedatabase.app",
      projectId: "landslide-12493",
      storageBucket: "landslide-12493.firebasestorage.app",
      messagingSenderId: "1034471632324",
      appId: "1:1034471632324:web:a06762d48767c32829c891"
    };

    // Initialize Firebase if not already initialized
    if (!firebase.apps.length) {
      firebase.initializeApp(firebaseConfig);
    }
    
    firebaseDatabase = firebase.database();
    
    // Listen for device updates (landslide detection)
    listenForLandslides();
  }

  function listenForLandslides() {
    if (!firebaseDatabase) return;
    
    const devicesRef = firebaseDatabase.ref('devices');
    
    devicesRef.on('value', (snapshot) => {
      const devices = snapshot.val();
      if (!devices) return;
      
      Object.entries(devices).forEach(([deviceId, device]) => {
        // Check if landslide detected
        if (device.landslide === true) {
          const alertId = `${deviceId}-${device.lastUpdated || Date.now()}`;
          
          // Avoid duplicate alerts
          if (!pendingAlerts.find(a => a.id === alertId)) {
            const alert = {
              id: alertId,
              deviceId: deviceId,
              deviceName: device.name || deviceId,
              location: device.location || 'Unknown',
              vibration: device.vibration || 0,
              timestamp: device.lastUpdated || Date.now()
            };
            
            pendingAlerts.push(alert);
            
            // If app is in background, show notification
            if (isAppInBackground) {
              showBackgroundNotification(alert);
            }
          }
        }
      });
    });
  }

  function setupBackgroundMode() {
    if (window.cordova && window.cordova.plugins && window.cordova.plugins.backgroundMode) {
      const bgMode = cordova.plugins.backgroundMode;
      
      // Enable background mode
      bgMode.enable();
      
      // Configure background mode
      bgMode.setDefaults({
        title: 'Landslide Detection Active',
        text: 'Monitoring for seismic activity...',
        icon: 'icon',
        color: '00B4A0',
        resume: true,
        hidden: false,
        silent: false
      });
      
      // Keep app awake
      bgMode.on('activate', function() {
        bgMode.disableWebViewOptimizations();
        console.log('Background mode activated');
      });
      
      bgMode.on('deactivate', function() {
        console.log('Background mode deactivated');
      });
    }
  }

  function setupLocalNotifications() {
    if (window.cordova && window.cordova.plugins && window.cordova.plugins.notification) {
      // Request permission
      cordova.plugins.notification.local.requestPermission(function(granted) {
        console.log('Notification permission:', granted);
      });
      
      // Handle notification click
      cordova.plugins.notification.local.on('click', function(notification) {
        console.log('Notification clicked:', notification);
        // Bring app to foreground
        if (cordova.plugins.backgroundMode) {
          cordova.plugins.backgroundMode.moveToForeground();
        }
      });
    }
  }

  function showBackgroundNotification(alert) {
    if (window.cordova && window.cordova.plugins && window.cordova.plugins.notification) {
      const notificationId = parseInt(alert.timestamp.toString().slice(-6));
      
      cordova.plugins.notification.local.schedule({
        id: notificationId,
        title: '🚨 LANDSLIDE ALERT!',
        text: `${alert.deviceName} at ${alert.location} - Vibration: ${alert.vibration}`,
        foreground: true,
        launch: true,
        priority: 2,
        visibility: 1,
        vibrate: true,
        sound: 'file://alarm.mp3',
        icon: 'res://icon',
        smallIcon: 'res://icon',
        color: 'FF0000',
        led: { color: 'FF0000', on: 500, off: 500 },
        badge: pendingAlerts.length,
        data: { alert: alert },
        actions: [
          { id: 'acknowledge', title: 'Acknowledge' },
          { id: 'view', title: 'View Details' }
        ]
      });
      
      // Play alarm sound using native audio
      playAlarmSound();
    }
  }

  function playAlarmSound() {
    if (window.Media) {
      // Use Cordova Media plugin for background audio
      const alarmPath = cordova.file.applicationDirectory + 'www/alarm.mp3';
      const alarm = new Media(alarmPath,
        function() { console.log('Alarm played successfully'); },
        function(err) { console.error('Alarm error:', err); }
      );
      alarm.play();
      
      // Stop after 10 seconds
      setTimeout(() => alarm.stop(), 10000);
    }
  }

  function onAppPause() {
    isAppInBackground = true;
    console.log('App paused - background monitoring active');
    
    // Ensure background mode is enabled
    if (window.cordova && window.cordova.plugins && window.cordova.plugins.backgroundMode) {
      cordova.plugins.backgroundMode.enable();
    }
  }

  function onAppResume() {
    isAppInBackground = false;
    console.log('App resumed');
    
    // Clear notification badge
    if (window.cordova && window.cordova.plugins && window.cordova.plugins.notification) {
      cordova.plugins.notification.local.clearAll();
    }
    
    // Dispatch event for React app to handle pending alerts
    if (pendingAlerts.length > 0) {
      window.dispatchEvent(new CustomEvent('cordova-pending-alerts', {
        detail: { alerts: pendingAlerts }
      }));
    }
  }

  // Expose methods for React app
  window.CordovaAlerts = {
    getPendingAlerts: function() {
      return pendingAlerts;
    },
    clearAlert: function(alertId) {
      pendingAlerts = pendingAlerts.filter(a => a.id !== alertId);
    },
    clearAllAlerts: function() {
      pendingAlerts = [];
    },
    isBackground: function() {
      return isAppInBackground;
    }
  };

})();
