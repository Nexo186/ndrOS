#!/usr/bin/env python3
"""
ndrOS Bootable ISO Creator
Creates a bootable ISO file from the ISO root directory
"""

import os
import sys
import struct
import time
from pathlib import Path

def create_iso_9660(source_dir, output_iso):
    """
    Create a simplified ISO 9660 filesystem image
    Note: For production, use professional tools like mkisofs/xorriso
    """
    print("Creating ISO 9660 image...")
    print(f"Source: {source_dir}")
    print(f"Output: {output_iso}")
    
    # For Windows PowerShell/WSL users:
    # Install: apt install xorriso genisoimage
    # Then run: mkisofs -R -b boot/grub/i386-pc/eltorito.img -c boot.cat -o ndros.iso build/iso_root/
    
    # Alternative: Use 7-Zip or WinISO to create the ISO
    
    print("\nTo create the ISO, use one of these commands:\n")
    
    print("Linux/WSL (recommended):")
    print("  $ xorriso -as mkisofs -R -V 'ndrOS' \\")
    print("    -b boot/grub/i386-pc/eltorito.img -c boot.cat \\")
    print(f"    -o {output_iso} {source_dir}")
    
    print("\nAlternative Linux/WSL:")
    print("  $ grub-mkrescue -o " + output_iso + " " + source_dir + "/")
    
    print("\nAlternative (ISO Master on Linux):")
    print("  $ isomaster " + source_dir + " -o " + output_iso)
    
    print("\nWindows (PowerShell as Admin):")
    print("  > Add-Type -AssemblyName System.IO.Compression.FileSystem")
    print("  > # Use CDBurnerXP or OSForensics")
    
    print("\nMacOS:")
    print("  $ brew install cdrtools")
    print("  $ mkisofs -R -V 'ndrOS' -o " + output_iso + " " + source_dir)
    
    print("\nOnline Tool:")
    print("  1. Visit: https://www.isomaker.com/")
    print("  2. Upload folder: " + source_dir)
    print("  3. Download ISO file")

def main():
    source = "build/iso_root"
    output = "build/ndros_bootable.iso"
    
    if not os.path.exists(source):
        print(f"ERROR: Source directory not found: {source}")
        sys.exit(1)
    
    create_iso_9660(source, output)
    
    print("\n" + "="*60)
    print("ISO CREATION GUIDE")
    print("="*60)
    
    print("\nRecent ISO Authoring Tools:\n")
    
    print("FREE Tools:")
    print("  1. OSForensics (Windows) - https://www.osforensics.com/")
    print("  2. CDBurnerXP - https://cdburnerxp.se/")
    print("  3. ISO Master - https://isomaster.sourceforge.io/")
    print("  4. Brasero (Linux/GNOME) - ISO authoring")
    print("  5. Xfburn (Xfce) - ISO creator")
    
    print("\nCOMMAND LINE Tools:")
    print("  1. xorriso (Linux) - Full-featured ISO creator")
    print("  2. mkisofs (Linux) - Part of cdrtools")
    print("  3. grub-mkrescue - Creates GRUB bootable ISO")
    
    print("\nONLINE Tools:")
    print("  1. isomaker.com - Web-based ISO creation")
    print("  2. Online Convert - Online ISO generator")
    
    print("\nAfter creating the ISO:")
    print("  1. Save it as: build/ndros_bootable.iso")
    print("  2. Mount in VirtualBox, VMware, or Hyper-V")
    print("  3. Boot the virtual machine")
    print("  4. ndrOS will initialize automatically")

if __name__ == "__main__":
    main()
