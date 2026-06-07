# Portuguese-Citizen-Card-Bookmarks-Application

A C++ application that authenticates users via Portuguese Citizen Card (CC) and allows them to manage personal bookmarks.

## Table of Contents
- [Overview](#overview)
- [Features](#features)
- [Architecture](#architecture)
- [Prerequisites](#prerequisites)
- [Setup](#setup)
- [Building and Running](#building-and-running)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Security Features](#security-features)
- [Troubleshooting](#troubleshooting)

## Overview

This application demonstrates secure user authentication using the Portuguese eID (Cartão de Cidadão) infrastructure. It leverages the [Portuguese eID Middleware SDK](https://amagovpt.github.io/docs.autenticacao.gov/manual_sdk.html) to read and validate citizen card certificates and extract user information. After the user has been authenticated, it provides a personalized bookmark management system.

The project was created based on an assignment requirements, implementing a practical example personal authentication and secure data management using smartcard technology.

## Features

- **Citizen Card Authentication**: Secure user authentication using Portuguese Citizen Card.
- **Certificate Validation**: Validates the complete certificate chain (Root CA, CA, and user certificate).
- **User Data Extraction**: Retrieves user information including name and document number.
- **Photo Extraction**: Saves user's photo from the citizen card.
- **Bookmark Management**: 
  - Add bookmarks;
  - Remove bookmarks (To be implemented);
  - View existing bookmarks;
  - Per-user bookmark storage using CSV files.
- **Session Management Protection**: Real-time card insertion/removal detection

## Architecture

### Core Components

1. **main.cpp**: Application entry point and state machine
   - Initializes the eID SDK
   - Manages card reader detection and selection
   - Handles card events (insertion/removal)

2. **bookmarks.cpp/h**: Bookmark management module
   - Read user bookmarks from CSV files
   - Write or remove bookmarks to user-specific CSV files
   - Uses rapidcsv library for CSV parsing

3. **rapidcsv.h**: Third-party CSV parsing library (header-only)

### Data Flow

```

[Card Reader] → [eID Middleware] → [Certificate Validation] → [User Authentication] → [Bookmark Management] → [CSV Storage]
                                                     
```

## Prerequisites

### Software Requirements

- **Operating System**: Linux
- **Compiler**: g++ with C++11 support or later
- **Portuguese eID Middleware**: pteidlib library
- **Card Reader**: Compatible smartcard reader
- **Make**: GNU Make for building

### Hardware Requirements

- Computer with Linux installed
- Portuguese Citizen Card (Cartão de Cidadão)
- USB smartcard reader compatible with PC/SC

## Setup

### 1. Install Portuguese eID Middleware

Download and install the Portuguese eID Middleware from the official source:
- Visit: https://amagovpt.github.io/docs.autenticacao.gov/manual_sdk.html#instala%C3%A7%C3%A3o-do-sdk
- Download the middleware package for your Linux distribution
- Follow the installation instructions

### 2. Install System Dependencies

```bash
sudo apt-get update
sudo apt-get install build-essential
sudo apt-get install pcscd pcsc-tools libpcsclite-dev
```

#### On Linux:

1. Install USB/IP tools:
```bash
sudo apt install linux-tools-generic hwdata usbutils
sudo update-alternatives --install /usr/local/bin/usbip usbip $(ls /usr/lib/linux-tools/*/usbip | tail -n1) 20
```

2. Start the PC/SC daemon:
```bash
sudo service pcscd restart
```

3. Verify card reader detection:
```bash
sudo pcsc_scan
```

### 4. Clone and Setup Project

```bash
# Navigate to the project directory
cd TP1-main

# The project will create necessary directories on first build
```

## Building and Running

### Build the Application

```bash
make build
```

This will:
- Compile the application with all necessary flags
- Link against the pteidlib library
- Create the `bookmarks` executable
- Create the `users/images/` directory for storing user photos

### Run the Application

```bash
# On Linux with sudo privileges
sudo ./bookmarks
```

**Note**: Root privileges are required to access the smartcard reader device.

### Clean Build Artifacts

```bash
make clean
```

## Usage

### Starting the Application

1. Run the application using `sudo ./bookmarks`
2. The application will detect available card readers
3. Select a card reader from the list
4. Insert your Portuguese Citizen Card when prompted

### Authentication Process

1. **Card Detection**: Application waits for card insertion
2. **Certificate Validation**: Validates the certificate chain
3. **User Data Extraction**: Reads name and document number
4. **Photo Extraction**: Saves user photo to `users/images/[CC_NUMBER].jpg`

### Managing Bookmarks

Once authenticated, you'll see a menu:

```
Menu:
1. Check bookmarks
2. Write a new bookmark
3. Remove a bookmark (Not available)
0. Exit
```

- **Option 1**: Display all your saved bookmarks.
- **Option 2**: Add a new bookmark (enter URL or text).
- **Option 3**: Remove a bookmark from saved bookmarks. (Not available)
- **Option 0**: Exit the application.

### Data Storage

- Bookmarks are stored in: `users/[CC_NUMBER].csv`
- Photos are stored in: `users/images/[CC_NUMBER].jpg`

## Project Structure

```
cc_bookmark_app/
│
├── main.cpp                    # Main application logic and state machine
├── bookmarks.cpp               # Bookmark management implementation
├── bookmarks.h                 # Bookmark management header
├── rapidcsv.h                  # CSV parsing library (header-only)
├── Makefile                    # Build configuration
├── README.md                   # 
├── LICENSE                     # License information
│
└── users/                      # Created at runtime
    └── images/                 # Image folder containing user photos.

```

## Security Features

1. **Certificate Chain Validation**: 
   - Validates Root CA certificate
   - Validates intermediate CA certificate
   - Ensures the entire chain is trusted

2. **Real-time Authentication**:
   - Monitors card presence
   - Automatically logs out when card is removed
   - Prevents unauthorized access

3. **User Isolation**:
   - Each user's data is stored separately
   - File names are based on citizen card numbers
   - No cross-user data access

4. **eID Middleware Integration**:
   - Uses official Portuguese eID SDK
   - Leverages cryptographic smartcard operations
   - Complies with Portuguese eID standards

## Troubleshooting

### Card Reader Not Detected

```bash
# Restart the PC/SC service
sudo service pcscd restart

# Verify reader is visible
sudo pcsc_scan
```

### Permission Denied

Make sure to run the application with sudo:
```bash
sudo ./bookmarks
```

### Certificate Validation Fails

Ensure your system has the latest Portuguese eID Middleware and root certificates are up to date.

### Compilation Errors

Verify that pteidlib is properly installed:
```bash
ldconfig -p | grep pteid
```

## References

- Portuguese eID Middleware: https://amagovpt.github.io/docs.autenticacao.gov/manual_sdk.html
- rapidcsv library: https://github.com/d99kris/rapidcsv
