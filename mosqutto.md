100%
Yes. Once the broker is installed, listening on the network and allowed through the firewall, you can test. Do these steps in an **Administrator** PowerShell (right-click, Run as administrator).

**1. Download and install**

- Get the Windows installer from [mosquitto.org/download](https://mosquitto.org/download/) and run it with the defaults.
- It installs to `C:\Program Files\mosquitto` and registers a Windows service named `mosquitto`.

**2. Allow outside connections**

By default Mosquitto 2.x only accepts connections from your own computer, so the ESP32 would be refused. Open the config file:

```powershell
notepad "C:\Program Files\mosquitto\mosquitto.conf"
```

Add these two lines at the bottom and save:

```conf
listener 1883
allow_anonymous true
```

Then restart the service:

```powershell
Restart-Service mosquitto
```

If it says the service doesn't exist or won't start, run the broker in the foreground to see the error. Stop the service first so they don't both claim the port:

```powershell
& "C:\Program Files\mosquitto\mosquitto.exe" -c "C:\Program Files\mosquitto\mosquitto.conf" -v
```

**3. Open the firewall port**

```powershell
New-NetFirewallRule -DisplayName "Mosquitto MQTT 1883" -Direction Inbound -Protocol TCP -LocalPort 1883 -Action Allow -Profile Private
```

This only applies when Windows labels your Wi-Fi as a Private network. If your connection is labeled Public, change `-Profile Private` to `-Profile Private,Public`, or switch the network to Private in Settings.

**4. Check that it's listening on the network**

```powershell
netstat -an | findstr 1883
```

You want to see `0.0.0.0:1883` with `LISTENING`. If you only see `127.0.0.1:1883`, the config change didn't take effect, so recheck step 2.

**5. Test it, first without the ESP32**

1. Find your IP with `ipconfig`. It's the IPv4 Address, for example `192.168.1.50`.
2. In one window, start a listener:
   ```powershell
   & "C:\Program Files\mosquitto\mosquitto_sub.exe" -h localhost -t hello -v
   ```
3. In a second window, publish using your **LAN IP** rather than `localhost`:
   ```powershell
   & "C:\Program Files\mosquitto\mosquitto_pub.exe" -h 192.168.1.50 -t hello -m "test"
   ```
4. The first window should print `hello test`.

Using the LAN IP in step 3 tests the same path the ESP32 will use. If it works, the broker and the firewall are set up correctly. Then put that IP in `BROKER_URI` in `main.c`, flash the ESP32, and keep the listener window open.

If step 3 hangs or fails, the firewall rule is usually the cause. Check that the network profile matches the rule from step 3.
