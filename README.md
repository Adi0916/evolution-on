# Evolution On

Evolution On keeps the Evolution mail client running in the background and adds
a system tray menu for showing, hiding, or quitting the application.

> **Project status:** This repository is a community effort to revive and
> maintain the legacy Evolution On plugin. The original project appears no
> longer actively maintained. This is not an official Evolution or GNOME
> project. The plugin depends on Evolution's legacy EPlugin interface, so it
> only works with Evolution versions that still support it.

**[Install](#install)** · [Icons](#tray-icons) · [Usage](#usage) · [Settings](#settings) ·
[Troubleshooting](#troubleshooting) · [Credits](#credits) · [License](#license)

## Install

These instructions are for Ubuntu and Debian. Install the build dependencies:

```sh
sudo apt update
sudo apt install -y git build-essential autoconf automake libtool intltool \
  gnome-common pkg-config libgtk-3-dev evolution-dev \
  libayatana-appindicator3-dev libnotify-dev \
  gnome-shell-extension-appindicator
```

Clone, build, and install the plugin:

```sh
git clone https://github.com/Adi0916/evolution-on.git
cd evolution-on
./autogen.sh
./configure --prefix=/usr
make
sudo make install
```

After installation:

1. Restart Evolution completely.
2. In Evolution, open **Edit → Plugins** and enable **Evolution On**.

The GNOME Shell **AppIndicator and KStatusNotifierItem Support** extension displays the
tray icon. If the icon does not appear, enable that extension in **Extensions**
and log out and back in.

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

The three hide options are enabled by default.

## Troubleshooting

**No tray icon?** Enable **AppIndicator and KStatusNotifierItem Support** in
the **Extensions** app, then log out and back in.

**The plugin does not work with your Evolution version?** It requires an
Evolution version that still supports the legacy EPlugin interface.

## Credits

This repository builds on earlier work:

- **Kostadin Atanasov** is credited in the original Evolution On sources.
- **Lucian Langa** initiated and maintained the earlier evolution-tray plugin.
- **Edwin Stang** is credited as a contributor to that plugin.
- **Adi0916** is reviving and maintaining this repository.

GitHub lists these accounts as contributors to this repository:
[KostadinAtanasov](https://github.com/KostadinAtanasov),
[Adi0916](https://github.com/Adi0916), [vuntz](https://github.com/vuntz),
[mathieu-lemay](https://github.com/mathieu-lemay),
[vkulpa](https://github.com/vkulpa), [FunkyM](https://github.com/FunkyM),
[rtimush](https://github.com/rtimush), and [subes](https://github.com/subes).
See the [GitHub contributors page](https://github.com/Adi0916/evolution-on/graphs/contributors)
for the up-to-date list.

## License

This project is distributed under the GNU General Public License, version 2
or (at your option) any later version. See [COPYING](COPYING).
