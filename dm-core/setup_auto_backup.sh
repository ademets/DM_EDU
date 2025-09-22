#!/bin/bash

echo "Auto-Backup Setup Script"
echo "========================"
echo "This script sets up automatic backup to OneDrive after every git commit."
echo ""

# Check if we're in a git repository
if [ ! -d ".git" ]; then
    echo "❌ Error: Not in a git repository."
    echo "   Please run this script from the root of your git repository."
    exit 1
fi

# Check if backup script exists
if [ ! -f "backup.sh" ]; then
    echo "❌ Error: backup.sh not found in current directory."
    echo "   Please ensure backup.sh exists before setting up auto-backup."
    exit 1
fi

# Check if hook already exists
HOOK_FILE=".git/hooks/post-commit"
if [ -f "$HOOK_FILE" ]; then
    echo "⚠️  Post-commit hook already exists."
    read -p "Do you want to overwrite it? (y/N): " -n 1 -r
    echo
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        echo "Setup cancelled."
        exit 0
    fi
fi

# Create the post-commit hook
cat > "$HOOK_FILE" << 'EOF'
#!/bin/bash

# Git post-commit hook to automatically backup to OneDrive
# This runs after every successful commit

echo ""
echo "🔄 Auto-backup triggered by git commit..."
echo "=========================================="

# Get the project root directory (where .git is located)
PROJECT_ROOT="$(git rev-parse --show-toplevel)"

# Check if backup script exists
BACKUP_SCRIPT="$PROJECT_ROOT/backup.sh"
if [ ! -f "$BACKUP_SCRIPT" ]; then
    echo "⚠️  Backup script not found at $BACKUP_SCRIPT"
    echo "   Auto-backup skipped."
    exit 0
fi

# Make sure backup script is executable
if [ ! -x "$BACKUP_SCRIPT" ]; then
    chmod +x "$BACKUP_SCRIPT"
fi

# Run the backup script in auto mode
echo "📁 Running backup to OneDrive..."
cd "$PROJECT_ROOT"
"$BACKUP_SCRIPT" --auto
BACKUP_STATUS=$?

if [ $BACKUP_STATUS -eq 0 ]; then
    echo "✅ Auto-backup completed successfully!"
else
    echo "❌ Auto-backup failed (exit code: $BACKUP_STATUS)"
    echo "   You can manually run: ./backup.sh"
fi

echo ""
EOF

# Make the hook executable
chmod +x "$HOOK_FILE"

echo "✅ Auto-backup setup completed!"
echo ""
echo "📋 What happens now:"
echo "   • Every time you run 'git commit', backup.sh will run automatically"
echo "   • Your project will be backed up to OneDrive/GIT/<project_name>"
echo "   • You'll see backup status after each commit"
echo ""
echo "🧪 Test it:"
echo "   1. Make a small change to any file"
echo "   2. Run: git add . && git commit -m 'Test auto-backup'"
echo "   3. Watch the automatic backup happen!"
echo ""
echo "⚙️  To disable auto-backup:"
echo "   rm .git/hooks/post-commit"
echo ""
echo "🔧 To modify backup behavior:"
echo "   Edit: .git/hooks/post-commit"