# Volume Scroll

A program for controlling computer volume with mouse wheel.

## What is it and why?

Instead of searching for volume buttons on the keyboard or in the system tray, simply move your cursor to the top-right corner of the screen and scroll the mouse wheel:
- **Scroll up** - volume up
- **Scroll down** - volume down

The program shows the standard Windows system volume slider, as if you pressed F2/F3 keys. Works over any programs - browsers, games, video players.

## Compatibility

**Windows only:**
- Windows 7
- Windows 8/8.1  
- Windows 10
- Windows 11

The program uses specific Windows features and does not work on Mac or Linux.

## How to use

1. **Download** `VolumeScroll.exe`
2. **Run** the file **as administrator** (right click → "Run as administrator")
3. The program will start working automatically - you will see an open console.
4. **Move cursor** to the top-right corner of the screen (100×100 pixels area)
5. **Scroll mouse wheel** to change volume

### Stopping the program:
- Close the console window
- Or press Ctrl+C in the console
- Or use Task Manager

### Auto-start:
To make the program start with Windows, copy `VolumeScroll.exe` to the startup folder:
```
C:\Users\[USERNAME]\AppData\Roaming\Microsoft\Windows\Start Menu\Programs\Startup
```

## Requirements

- **Administrator privileges** to run (required)
- Working audio device in Windows