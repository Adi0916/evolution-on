# Evolution On

Evolution On keeps the Evolution mail client running in the background and adds
a system tray menu for showing, hiding, or quitting the application.

> **Project status:** This repository is an effort to revive and
> maintain the legacy Evolution On plugin. The original project appears no
> longer actively maintained. This is not an official Evolution or GNOME
> project.
>
> **Tested with:** Ubuntu 26.04.01 and Evolution 3.56.2-9.

## Install

These instructions are for Ubuntu and Debian. Install the build dependencies:

```sh
sudo apt update
sudo apt install -y git build-essential meson ninja-build gettext pkg-config \
  libgtk-3-dev evolution-dev \
  libayatana-appindicator3-dev libnotify-dev \
  gnome-shell-extension-appindicator
```

Clone, build, and install the plugin:

```sh
git clone https://github.com/Adi0916/evolution-on.git
cd evolution-on
meson setup _build --prefix=/usr
meson compile -C _build
sudo meson install -C _build
```

After installation:

1. Restart Evolution completely.
2. In Evolution, open **Edit → Preferences → Plugins** and enable **Evolution On**.

The GNOME Shell **AppIndicator and KStatusNotifierItem Support** extension (on Debian) or the **Ubuntu AppIndicators** extension (pre-installed by default on Ubuntu) displays the tray icon. If the icon does not appear, install and enable the relevant extension in **Extensions**, then log out and back in.

## Tray icons

| Icon | Meaning |
| :---: | --- |
| <img width="64" height="64" alt="mail-unread" src="https://github.com/user-attachments/assets/20208ba9-294b-4a89-9458-0af1063e64ef" /> | New, unread mail |
| <img width="64" height="64" alt="evolution" src="https://github.com/user-attachments/assets/9cdb844d-cac1-41fb-a80b-07b0d914ebb3" /> | Mail has been read |


## Usage

- Closing or minimizing Evolution's window hides it; Evolution keeps running.
- Use the tray menu to show or hide Evolution, open **Properties**, or **Quit**.
- The tray icon changes to its attention state when new mail arrives. Showing
  Evolution from the tray menu takes you to the folder that received the latest
  new mail.
- Desktop notifications are available when the plugin is built with `libnotify`
  and notifications are enabled in **Properties**.

## Settings

Open **Properties** from the tray menu to change:

- **Hide on startup**
- **Hide on minimize**
- **Hide on close**
- **Show a notification for new mail** (available when built with `libnotify`)
