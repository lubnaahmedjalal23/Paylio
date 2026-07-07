# Paylio

### Accessibility-First Wearable UPI Payment System

Paylio is a personal project that I'm building with the goal of making digital payments more accessible for visually impaired users. The idea is to create a wearable payment device that allows a user to authenticate, navigate, and complete UPI transactions independently through voice guidance, haptic feedback, and simple tactile controls.

At the moment, this repository contains the Linux simulator for the project. Instead of jumping directly to hardware, I wanted to build and test the complete software architecture first. This simulator models how the device boots, authenticates a user, processes a payment, stores transactions, and manages settings before moving everything to an ESP32-based wearable.

---

## Why Paylio?

Digital payments have become a part of everyday life, but most existing solutions depend on smartphones and visual interfaces. For many visually impaired users, completing a payment independently can still be challenging.

Paylio is my attempt to rethink that experience by designing a device where accessibility is considered from the beginning rather than added later.

The long-term vision is a wearable device that can:

- authenticate the user using a fingerprint sensor
- guide the user through voice prompts
- provide haptic feedback for confirmation and errors
- support secure UPI payments
- work with minimal screen interaction

---

## Current Progress

The Linux simulator currently includes:

- Boot Manager
- Persistent Configuration Manager
- Setup Wizard
- State Machine
- Authentication Flow
- Home Menu
- Payment Flow Simulation
- Transaction Manager
- Transaction History
- Settings Module
- Logger
- Voice and Haptic abstraction layers

The goal of this simulator is not to perform real payments but to validate the overall software architecture before deploying it to hardware.

---

## Project Architecture

The project is divided into three major layers.

### User Interface Layer

Responsible for everything the user interacts with.

- Setup
- Authentication
- Home
- Payment
- Profile
- History
- Settings

---

### Authorization Layer

Responsible for verifying the identity of the user before any payment is processed.

Current simulator:

- Fingerprint simulation
- Device verification
- Session handling

Future hardware:

- R503 Fingerprint Sensor
- Secure device authentication
- Session tokens

---

### Transaction Layer

Responsible for the payment workflow.

Current simulator:

- Merchant selection
- Payment confirmation
- Device token generation
- Payment processing simulation
- Transaction storage

Future implementation:

- HTTPS communication
- Backend integration
- PSP communication
- Secure payment requests

---

## Current Flow

```
Power On

↓

Boot Manager

↓

Authentication

↓

Home

↓

Payment

↓

Confirm

↓

Payment Engine

↓

Transaction Saved

↓

History

↓

Shutdown
```

---

## Project Structure

```
include/

src/
    boot/
    state/
    ui/
    services/
        auth/
        config/
        logger/
        payment/
        transaction/
        security/
    hal/

docs/

Makefile
```

---

## Tech Stack

Current

- C
- GCC
- Linux Mint
- Make
- Git

Planned

- ESP32-S3
- ESP-IDF
- FreeRTOS
- OLED Display
- Fingerprint Sensor
- NFC
- HTTPS
- FastAPI

---

## What's Next?

The next phase of the project is moving from the simulator to real hardware.

The focus will be on:

- ESP32 firmware
- OLED display interface
- Voice output
- Braille button navigation
- Fingerprint authentication
- Wi-Fi communication
- Backend APIs
- Secure transaction flow

The Linux simulator will continue to act as the reference implementation while new hardware features are added.

---

## About Me

I'm **Lubna Ahmed Jalal**, currently pursuing my Master's in Cyber Security at Osmania University.

I'm interested in cybersecurity, embedded systems, accessibility engineering, and building technology that solves real-world problems. Paylio is my attempt to combine those interests into a single project that has both technical depth and social impact.

---

## License

MIT License

Copyright © 2026 Lubna Ahmed Jalal
