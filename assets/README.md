# Demonware-OS Assets

This directory contains images and resources for Demonware-OS.

## Directory Structure

```
assets/
├── boot/           # Boot screen images
│   ├── logo.bmp    # Main OS logo for boot screen
│   └── loading.bmp # Loading animation frames
├── desktop/        # Desktop environment images
│   ├── wallpaper.bmp # Desktop background
│   └── icons/      # Desktop icons
├── settings/       # Settings screen images
│   └── icons/      # Settings panel icons
└── icons/          # System icons
    ├── terminal.bmp
    ├── settings.bmp
    ├── files.bmp
    ├── browser.bmp
    ├── games.bmp
    └── info.bmp
```

## Image Requirements

- **Format**: 24-bit BMP (uncompressed)
- **Color Depth**: 32-bit RGBA preferred
- **Resolution**: 
  - Logo: 256x256 pixels
  - Wallpaper: 1024x768 pixels
  - Icons: 64x64 pixels
  - Settings icons: 32x32 pixels

## Integration

Once you place your images in the appropriate directories, the OS will automatically:
1. Display the logo during boot
2. Set the desktop wallpaper
3. Show desktop icons
4. Load settings panel graphics

The graphics system will automatically scale images to fit the screen resolution while maintaining aspect ratio where appropriate.

## Adding Your Images

To add your images from the zip file:

1. Extract the zip file
2. Place images in the appropriate subdirectories
3. Ensure they are in BMP format
4. Rebuild the OS with `make clean && make`

The graphics loader will automatically detect and load the images during system startup.
