#!/bin/bash

echo "========================================="
echo "        GCC INSTALLER FOR WINDOWS"
echo "========================================="

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

# Function to check if command exists
command_exists() {
    command -v "$1" &> /dev/null
}

# Function to download file
download_file() {
    local url="$1"
    local output="$2"
    
    if command_exists curl; then
        curl -L -o "$output" "$url"
    elif command_exists wget; then
        wget -O "$output" "$url"
    else
        echo -e "${RED}❌ Neither curl nor wget available. Cannot download.${NC}"
        return 1
    fi
}

# Check current GCC
if command_exists gcc; then
    echo -e "${GREEN}✅ GCC is already available!${NC}"
    gcc --version
    exit 0
fi

echo "🔍 Checking environment..."

# Try different methods
echo ""
echo "1. 🔄 Checking MSYS2 pacman..."
if command_exists pacman; then
    echo -e "${YELLOW}📦 Installing GCC via pacman...${NC}"
    pacman -Syu --noconfirm
    pacman -S --noconfirm mingw-w64-x86_64-gcc
    if command_exists gcc; then
        echo -e "${GREEN}✅ GCC installed successfully via pacman!${NC}"
        gcc --version
        exit 0
    fi
fi

echo ""
echo "2. 💼 Setting up portable GCC..."
mkdir -p portable_gcc
cd portable_gcc

# Try different download URLs
URLS=(
    "https://github.com/brechtsanders/winlibs_mingw/releases/download/13.2.0-16.0.6-11.0.0-msvcrt-r2/winlibs-x86_64-posix-seh-gcc-13.2.0-llvm-16.0.6-mingw-w64msvcrt-11.0.0-r2.7z"
    "https://winlibs.com/download/winlibs-x86_64-posix-seh-gcc-13.2.0-llvm-16.0.6-mingw-w64msvcrt-11.0.0-r2.7z"
)

for url in "${URLS[@]}"; do
    echo -e "${YELLOW}📥 Trying: $(basename "$url")${NC}"
    if download_file "$url" "gcc.7z"; then
        if [ -f "gcc.7z" ] && [ $(wc -c < "gcc.7z") -gt 1000000 ]; then
            echo -e "${GREEN}✅ Download successful!${NC}"
            break
        else
            echo -e "${RED}❌ Download failed or file too small${NC}"
            rm -f gcc.7z
        fi
    fi
done

# Extract
if [ -f "gcc.7z" ]; then
    echo "🔧 Extracting GCC..."
    if command_exists 7z; then
        7z x gcc.7z -y
    else
        echo -e "${YELLOW}📦 Installing 7zip...${NC}"
        pacman -S --noconfirm p7zip
        7z x gcc.7z -y
    fi
    
    # Find and setup GCC
    GCC_PATH=$(find . -name "gcc.exe" -type f | head -1)
    if [ -n "$GCC_PATH" ]; then
        GCC_DIR=$(dirname "$GCC_PATH")
        export PATH="$PWD/${GCC_DIR%/bin*}/bin:$PATH"
        echo 'export PATH="'$PWD'/${GCC_DIR%/bin*}/bin:$PATH"' >> ~/.bashrc
        echo -e "${GREEN}✅ Portable GCC setup complete!${NC}"
        gcc --version
    else
        echo -e "${RED}❌ Could not find GCC in extracted files${NC}"
    fi
else
    echo -e "${RED}❌ All download attempts failed${NC}"
fi

cd ..

# Final check
if command_exists gcc; then
    echo -e "${GREEN}🎉 GCC is now available!${NC}"
else
    echo -e "${RED}❌ GCC installation failed${NC}"
    echo ""
    echo "Next steps:"
    echo "1. Run Git Bash as Administrator and try: pacman -S mingw-w64-x86_64-gcc"
    echo "2. Download manually from: https://winlibs.com/"
    echo "3. Install Visual Studio Build Tools"
fi