# Boomaga as a Flatpak

`cmake -DFLATPAK=ON` prepares Boomaga for Flatpak: the desktop file, icons and
D-Bus service are named after the application ID `io.github.boomaga.boomaga`.

## Virtual printer

Opening, arranging, exporting and printing files works out of the box. Printing
*to* Boomaga from other applications needs a CUPS backend on the host, which a
Flatpak can't install by itself. Run this command once:

```sh
sudo sh "$(flatpak info --show-location io.github.boomaga.boomaga)/files/share/boomaga/host/setup-printer.sh"
```

To remove the printer, run the same command with `--remove` at the end. Do this
before uninstalling the Flatpak.

The backend saves the print job to `~/.var/app/io.github.boomaga.boomaga/cache`
with the privileges of the user, and passes it to Boomaga via D-Bus. Boomaga is
started when necessary.

It needs a writable `/usr` and a systemd user session (`/run/user/UID/bus`).
Therefore the virtual printer isn't available on image-based distributions such
as Fedora Silverblue.
