# OS Keystroke
Listen for keystrokes when Godot is not focused.

**TODO**: Move to a documentation page.  

## Prerequisite
```bash
# Scons.
sudo dnf install python3-scons;

# Provide GNU static libraries (Fedora doesn't come with it).
sudo dnf install libstdc++-static;

# Clang.
sudo dnf install clang;

# Clang-format.
sudo dnf install clang-tools-extra;

# Mingw64.
sudo dnf install mingw64-gcc-c++;

# X11 and XCB.
sudo dnf install libX11-devel;

# XCB XInput2.
sudo dnf install xinput;

# XCB util-keysyms.
sudo dnf install xcb-util-keysyms-devel;

# XCB RANDR.
sudo dnf install libXrandr-devel;
```

## Build

### Fedora
```bash
# Clone repository, submodules and only file needed.
git clone --recurse-submodules --filter=blob:none https://github.com/thiagola92/discord-social-sdk.git
cd discord-social-sdk

# Generate GDExtension API files.
cd godot-cpp
$GODOT --headless --dump-extension-api
scons custom_api_file=extension_api.json
cd ..

# Copy shared libraries.
cp --dereference /usr/lib64/libxcb-xinput.so.0 lib/
cp --dereference /usr/lib64/libxcb-keysyms.so.1 lib/
```

## Testing

Force executing with X11:  
```bash
GDK_BACKEND=x11 application-name
```
