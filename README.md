# suckless

## Dependencies

`base-devel`

`libX11`

`xorg-server`

`xorg-init`

`libxinerama` **(if you don't need multiple monitors don't install it and edit config.mk)**

`libxft`

## Patches
[Fibonacci](https://dwm.suckless.org/patches/fibonacci/)

[actualfullscreen](https://dwm.suckless.org/patches/actualfullscreen/)

[hide vacant tags](https://dwm.suckless.org/patches/hide_vacant_tags/)

[pertag](https://dwm.suckless.org/patches/pertag/)

[shift-tools](https://dwm.suckless.org/patches/shift-tools/)

[stacker](https://dwm.suckless.org/patches/stacker/)

[steam](https://dwm.suckless.org/patches/steam/)

[swallow](https://dwm.suckless.org/patches/swallow/)

[vanitygaps](https://dwm.suckless.org/patches/vanitygaps/)

[xresources](https://dwm.suckless.org/patches/xresources/)

## Install
clone this repo

```sh
git clone --depth=1 https://github.com/CD930/suckless
```

`$ cd suckless`

there are 6 folders, depending on what you want to install `cd` into it
now you can check and modify the config.h file or just 
```sh
make clean install
```
