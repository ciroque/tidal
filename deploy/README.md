# Running tidal on the Pi

tidal runs as a systemd service from `/opt/tidal`. Its logs go to the journal, and while it runs it
puts the display's console (`display.tty` in `tidal.config`, default `/dev/tty1`) into graphics mode,
so kernel, network and login text can't draw over the display.

## Install or upgrade

```sh
VERSION=0.4.0   # the release to install
sudo mkdir -p /opt/tidal
curl -fsSL "https://github.com/ciroque/tidal/releases/download/v$VERSION/tidal-$VERSION-aarch64.tar.gz" \
  | sudo tar -xz -C /opt/tidal --strip-components=1
sudo install -m 644 /opt/tidal/tidal.service /etc/systemd/system/tidal.service
sudo systemctl daemon-reload
sudo systemctl disable getty@tty1     # no login prompt on the display console
sudo systemctl enable tidal
sudo systemctl restart tidal
```

Upgrading this way overwrites `/opt/tidal/tidal.config`; keep a copy if you've changed it.

## Day to day

```sh
journalctl -u tidal -f          # follow the logs
systemctl status tidal          # is it running?
sudo systemctl restart tidal    # redraw now
```

## Getting the text console back

`sudo systemctl stop tidal` puts tty1 back into text mode; `sudo systemctl start getty@tty1` brings
back the login prompt. If tidal was killed with `SIGKILL` it can't restore text mode, and tty1 stays
blank until tidal runs again or the Pi reboots.
