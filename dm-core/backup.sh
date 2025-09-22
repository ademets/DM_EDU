#!/bin/bash

echo "Dancing Meshes - Backup Script"
echo "=============================="

# Configuration
PROJECT_NAME="dancing_meshes"
ONEDRIVE_BASE="/mnt/c/Users/ademe/OneDrive"
BACKUP_BASE_DIR="$ONEDRIVE_BASE/GIT"
BACKUP_DIR="$BACKUP_BASE_DIR/$PROJECT_NAME"

# Check if OneDrive directory exists
if [ ! -d "$ONEDRIVE_BASE" ]; then
    echo "Error: OneDrive directory not found at $ONEDRIVE_BASE"
    echo "Please check your OneDrive installation or update the path in this script."
    exit 1
fi

# Create GIT directory if it doesn't exist
if [ ! -d "$BACKUP_BASE_DIR" ]; then
    echo "Creating GIT directory: $BACKUP_BASE_DIR"
    mkdir -p "$BACKUP_BASE_DIR"
fi

# Check if git repository exists
if [ ! -d ".git" ]; then
    echo "Error: Not in a git repository. Please run this script from the project root."
    exit 1
fi

echo "Source: $(pwd)"
echo "Backup destination: $BACKUP_DIR"
echo ""

# Check if running in automated mode (no TTY)
AUTO_MODE=false
if [ "$1" = "--auto" ] || [ ! -t 0 ]; then
    AUTO_MODE=true
fi

# If backup directory exists, handle based on mode
if [ -d "$BACKUP_DIR" ]; then
    if [ "$AUTO_MODE" = true ]; then
        echo "Updating existing backup..."
    else
        echo "Backup directory already exists."
        read -p "Do you want to update the existing backup? (y/N): " -n 1 -r
        echo
        if [[ ! $REPLY =~ ^[Yy]$ ]]; then
            echo "Backup cancelled."
            exit 0
        fi
        echo "Updating existing backup..."
    fi
else
    echo "Creating new backup..."
fi

# Ensure we have the latest commits
echo "Checking git status..."
if ! git diff-index --quiet HEAD --; then
    if [ "$AUTO_MODE" = true ]; then
        echo "Note: Uncommitted changes detected, backing up committed state only."
    else
        echo "Warning: You have uncommitted changes."
        read -p "Do you want to continue with backup anyway? (y/N): " -n 1 -r
        echo
        if [[ ! $REPLY =~ ^[Yy]$ ]]; then
            echo "Please commit your changes first, then run backup again."
            exit 0
        fi
    fi
fi

# Create backup using git clone/pull
if [ -d "$BACKUP_DIR" ]; then
    echo "Updating backup..."
    cd "$BACKUP_DIR"
    
    # Update the backup
    if [ -d ".git" ]; then
        git pull
        echo "Backup updated successfully!"
    else
        echo "Error: Backup directory exists but is not a git repository."
        echo "Please remove $BACKUP_DIR and run backup again."
        exit 1
    fi
else
    echo "Creating backup..."
    # Clone the repository
    git clone "$(pwd)" "$BACKUP_DIR"
    
    if [ $? -eq 0 ]; then
        echo "Backup created successfully!"
    else
        echo "Error: Failed to create backup."
        exit 1
    fi
fi

# Return to original directory
cd "$(dirname "$0")"

# Show backup info
echo ""
echo "Backup Summary:"
echo "==============="
echo "Location: $BACKUP_DIR"
echo "Size: $(du -sh "$BACKUP_DIR" | cut -f1)"
echo "Last commit: $(git log -1 --format="%h - %s (%cr)")"
echo ""
echo "Backup completed successfully!"
echo ""
echo "Note: This backup is synchronized with OneDrive and will be"
echo "automatically synced to the cloud when OneDrive is running."