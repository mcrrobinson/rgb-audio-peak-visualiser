# RGB Audio Peak Visualiser

A networked audio peak visualiser. A **host** computer captures its own audio
output (loopback), measures the peak/volume level, and publishes that value over
the local network. One or more **listeners** subscribe to the stream and drive
RGB LED strips in time with the music.

The host and listener are each available in several languages so you can mix and
match them: Python, C#, and C++ for the host and listener, plus Arduino sketches
for microcontroller-driven strips. All components speak the same wire protocol,
so (for example) a Python host can drive a C# or C++ listener and vice versa.

## How it works

```
Host PC (audio loopback)                        Listener (Pi / Arduino)
+-----------------------+                        +------------------------+
| capture output audio  |   ZeroMQ PUB/SUB       | subscribe to stream    |
| measure peak / RMS    | ---------------------> | read peak value        |
| publish value         |   TCP, topic "A"       | drive RGB LED strip     |
+-----------------------+                        +------------------------+
```

- Transport is **ZeroMQ** in a publish/subscribe pattern over **TCP**.
- The host binds a `PUB` socket; listeners `connect` a `SUB` socket and
  subscribe to the topic `A`.
- Each message is two frames: the topic (`A`) followed by the peak value packed
  as an 8-byte double.
- The default port is **5555** (configurable). On Windows this port must be
  opened in the firewall on the host — see [Opening the firewall](#opening-the-firewall-windows-host).

## Repository layout

```
src/
  python_host/    Python host (PyAudio WASAPI loopback -> aiozmq PUB)
  python_slave/   Python listener for Raspberry Pi (NeoPixel strip)
  cs_host/        C# host (NAudio peak meter -> NetMQ PUB)
  cs_slave/       C# listener (console bar demo)
  cpp_host/       C++ host (ZeroMQ PUB, Visual Studio solution)
  cpp_slave/      C++ listener (ZeroMQ SUB, console demo)
  arduino_slave/  Arduino FastLED sketches (clear, rainbow, strobe, theatre)
imgs/             Screenshots used in this guide
requirements.txt  Python dependencies for the host
```

## Requirements

- A **host** computer that can capture its audio output.
  - On Windows the Python host uses the WASAPI loopback device.
- A **listener**: a [Raspberry Pi](https://www.raspberrypi.org/products/) with an
  addressable RGB strip, an Arduino with an addressable strip, or another PC for
  the console demos.
- An **addressable RGB LED strip** (the reference setup uses a 300-pixel
  WS2812B / NeoPixel strip).
- Both machines on the **same local network**.

Language-specific tooling:

- Python 3 for the Python host and listener.
- The .NET SDK for the C# host and listener.
- Visual Studio (or MSVC + ZeroMQ) for the C++ host and listener.
- The Arduino IDE with the FastLED library for the Arduino sketches.

## Getting started

Clone the repository (or download it as a zip and extract it):

```
git clone https://github.com/mcrrobinson/rgb-audio-peak-visualiser.git
```

Pick one host and one listener below.

### Python host

Located in `src/python_host`.

1. Install the dependencies (from the repository root):

   ```
   pip install -r requirements.txt
   ```

   > Note: `requirements.txt` pins a Windows WASAPI build of PyAudio, which is
   > needed for output loopback.

2. Adjust the configuration in `src/python_host/main.yml` to taste:

   ```yaml
   # Regards the output stream.
   stream:
     # Recorder information.
     defaultframes: 512
     # Determined by the output Hz by your chosen sample rate.
     CHUNK: 1024

   # Regarding the RPC connection.
   RPC:
     UUID: "A"        # topic the listener subscribes to
     port: 5555       # must be allowed through the firewall
     protocol: "tcp"
   ```

3. Run the host:

   ```
   python main.py
   ```

4. If everything is set up correctly you will see something like:

   ```
   RPC Stream Information:

           RPC Stream State: Active
           Host IP Address: 192.168.1.106:5555
           Loopback Device: Speakers (USB Audio CODEC)
   ```

   If your default output device does not support loopback, the host lists the
   WASAPI devices that do and asks you to pick one. Note the IP address shown —
   the listener needs it.

### Python listener (Raspberry Pi)

Located in `src/python_slave`. This drives a NeoPixel strip on GPIO 18 (300
pixels, GRB order) using the Adafruit CircuitPython NeoPixel library.

1. Copy the listener files onto the Pi (for example over SFTP):

   ```
   app.py
   listener.yml
   ```

2. Install the dependencies (NeoPixel driver, aiozmq, pyzmq, PyYAML), e.g.:

   ```
   pip install adafruit-circuitpython-neopixel aiozmq pyzmq PyYAML
   ```

3. Point the listener at the host in `listener.yml`:

   ```yaml
   RPC:
     IP: "192.168.1.106"   # the host's IP address
     port: 5555
     protocol: "tcp"
   ```

4. Run the listener:

   ```
   sudo python app.py
   ```

   (Driving NeoPixels on the Pi generally requires root.)

The `src/python_slave` folder also contains a set of standalone effect scripts
you can adapt — `rainbow.py`, `strobe.py`, `rabbit.py`, `specto.py`,
`solid-color.py`, `plain-white.py`, and `clear.py` (turns the strip off).

### C# host and listener

Located in `src/cs_host` and `src/cs_slave`. The host uses **NAudio** to read
the master peak value of the default render device and publishes it with
**NetMQ**; the listener subscribes with NetMQ and prints a live bar to the
console.

Host configuration lives in `src/cs_host/config.json`:

```json
{
  "DELAY": 40,
  "IP": "192.168.1.106",
  "PORT": "5555",
  "PROTOCOL": "tcp"
}
```

Build and run each project with the .NET SDK:

```
cd src/cs_host && dotnet run
cd src/cs_slave && dotnet run
```

### C++ host and listener

Located in `src/cpp_host` (Visual Studio solution `newCPPServer.sln`) and
`src/cpp_slave` (`newCPPClient.sln`). Both use **ZeroMQ** (`cppzmq`) and are the
most experimental of the components. Open the solution in Visual Studio, make
sure ZeroMQ is available to the linker, and build. The listener connects to the
host and prints the received value to the console.

### Arduino sketches

Located in `src/arduino_slave`. These are standalone **FastLED** sketches for a
WS2812B strip (300 LEDs on data pin 3) providing different lighting effects:
`rainbow`, `strobe`, `theatre`, and `clear`. Open a sketch in the Arduino IDE,
install the FastLED library, and flash it to your board.

## Opening the firewall (Windows host)

On Windows the host's port must be allowed through the firewall before a
listener can connect.

1. Open **Windows Firewall**.

   ![Windows Firewall](imgs/f1.jpg)

2. Go to **Advanced Settings**.

   ![Advanced Settings](imgs/f2.jpg)

3. Create a new **Inbound Rule**.

   ![New rule](imgs/f3.jpg)

4. Choose a **Port** rule.

   ![Port rule](imgs/f4.jpg)

5. Make sure **TCP** is selected, choose **Specific local ports**, and enter the
   port from your configuration (default `5555`).

   ![TCP specific ports](imgs/f5.jpg)

6. Click through the remaining prompts to finish. The host is now reachable and
   you can start a listener.

## FAQ

**I set everything up but the Raspberry Pi is not receiving anything. Why?**

Check that the listener can reach the host on the configured port. Confirm the
host and listener are on the same network and that `IP`/`port` in the listener
config match what the host prints on startup. On a Windows host, make sure the
firewall rule above is in place; as a test you can temporarily widen the rule to
allow **Any** protocol on that port.

## Roadmap

- UDP transport as an alternative to TCP.
- Further development of the C++ host and listener.
