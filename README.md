# termuxfetch

![preview](preview.jpg)

A system info fetch script for Termux written in C because bash is for people who hate performance.

Shows your device info with a slick ASCII logo, color-coded stats, nerd font icons, and a useless but pretty emoji bar at the bottom.

## Features

- Logo with that white-background Termux aesthetic
- OS, kernel, device model, uptime, CPU, memory, shell, architecture
- Termux version and Android version pulled straight from the system
- Package count so you know how much bloat you've accumulated
- Rainbow emoji bar because why the hell not
- Pure C. No interpreters. No dependencies. No excuses.

## Compile

```bash
clang -o termuxfetch termuxfetch.c
```

## Run

```bash
./termuxfetch
```
