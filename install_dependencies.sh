#!/bin/bash

# Installation script for bookmarks application dependencies

set -e

echo "========================================"
echo "Bookmarks App - Dependency Installation"
echo "========================================"
echo ""

# Detect distribution
if [ -f /etc/os-release ]; then
    . /etc/os-release
    OS=$ID
    VER=$VERSION_ID
else
    echo "Cannot detect OS distribution"
    exit 1
fi

echo "Distribution: $OS $VER"
echo ""

# Function to install on Debian/Ubuntu
install_debian() {
    echo "Installing dependencies for Debian/Ubuntu..."

    sudo apt-get update

    # Install build tools
    sudo apt-get install -y \
        build-essential \
        git
        # cmake \
        # pkg-config \
        # git

    # # Install PostgreSQL client libraries
    # sudo apt-get install -y \
    #     libpq-dev \
    #     postgresql-client

    # card reader tool
    sudo apt-get install -y pcsc-tools

    # Install libpqxx
    sudo apt-get install -y libpqxx-dev

    # Install libsodium
    sudo apt-get install -y libsodium-dev

    # Install Portuguese eID Middleware
    echo ""
    echo "Installing Portuguese eID Middleware..."
    if [ ! -d "/usr/local/lib" ] || [ ! -f "/usr/lib/libpteidlib.so" ]; then
        echo "Note: You may need to install pteid-mw manually from:"
        echo "https://www.autenticacao.gov.pt/web/guest/cc-aplicacao"
        echo ""
        echo "For Ubuntu/Debian, download and install the .deb package"
    fi

    echo "Debian/Ubuntu dependencies installed successfully!"
}

# Install based on distribution
case $OS in
    ubuntu|debian)
        install_debian
        ;;
    *)
        echo "Unsupported distribution: $OS"
        echo "Please install dependencies manually:"
        echo "  - CMake (>= 3.15)"
        echo "  - PostgreSQL client libraries"
        echo "  - libpqxx (>= 7.0)"
        echo "  - libsodium (>= 1.0.18)"
        echo "  - pteid-mw (Portuguese eID Middleware)"
        exit 1
        ;;
esac

echo ""
echo "========================================"
echo "Docker PostgreSQL Setup"
echo "========================================"
echo ""
echo "To start the PostgreSQL database in Docker, run:"
echo "  docker compose up -d"
echo ""
echo "Or manually with:"
echo "  docker run -d \\"
echo "    --name bookmarks-db \\"
echo "    -e POSTGRES_DB=bookmarks \\"
echo "    -e POSTGRES_USER=postgres \\"
echo "    -e POSTGRES_PASSWORD=secret \\"
echo "    -p 5432:5432 \\"
echo "    postgres:15"
echo ""

echo "========================================"
echo "Build Instructions"
echo "========================================"
echo "To compile the application:"
echo "          make buildall"
echo "To run the application:"
echo "          make run"
echo ""

echo "Installation complete!"
