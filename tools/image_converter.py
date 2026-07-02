#!/usr/bin/env python3
"""
Image Converter for SES-imagotag E300

Convert images to 248×128 monochrome format for the E-Ink display.
Supports various input formats and output formats suitable for embedded systems.
"""

import argparse
import sys
from pathlib import Path
from typing import Tuple, Optional, List
from dataclasses import dataclass
import struct

from PIL import Image, ImageDraw, ImageFont
import numpy as np
from rich.console import Console
from rich.table import Table
from rich.panel import Panel
from rich.progress import Progress, SpinnerColumn, TextColumn, BarColumn

# Display specifications
DISPLAY_WIDTH = 248
DISPLAY_HEIGHT = 128
BYTES_PER_ROW = DISPLAY_WIDTH // 8  # 31 bytes per row (248 bits)
TOTAL_BYTES = BYTES_PER_ROW * DISPLAY_HEIGHT  # 3968 bytes total

console = Console()

@dataclass
class ConversionOptions:
    """Options for image conversion."""
    input_path: Path
    output_path: Path
    output_format: str
    threshold: int = 128
    invert: bool = False
    rotate: int = 0
    flip_horizontal: bool = False
    flip_vertical: bool = False
    padding: int = 0
    padding_color: str = "white"
    dither: bool = False
    preview: bool = False
    verbose: bool = False

class ImageConverter:
    """Convert images to SES-imagotag E300 display format."""
    
    def __init__(self, options: ConversionOptions):
        self.options = options
        self.image: Optional[Image.Image] = None
        self.processed_image: Optional[Image.Image] = None
        self.binary_data: Optional[bytes] = None
        
    def load_image(self):
        """Load image from file."""
        try:
            with Progress(
                SpinnerColumn(),
                TextColumn("[progress.description]{task.description}"),
                transient=True,
            ) as progress:
                progress.add_task(description="Loading image...", total=None)
                
                self.image = Image.open(self.options.input_path)
                
                if self.options.verbose:
                    console.print(f"[green]Loaded image: {self.options.input_path}[/green]")
                    console.print(f"  Size: {self.image.size}")
                    console.print(f"  Mode: {self.image.mode}")
                    console.print(f"  Format: {self.image.format}")
                    
        except Exception as e:
            console.print(f"[red]Error loading image: {e}[/red]")
            raise
            
    def preprocess_image(self):
        """Preprocess image: resize, convert to grayscale, etc."""
        if self.options.verbose:
            console.print("[cyan]Preprocessing image...[/cyan]")
            
        # Convert to grayscale if needed
        if self.image.mode != 'L':
            self.image = self.image.convert('L')
            if self.options.verbose:
                console.print("  Converted to grayscale")
                
        # Apply rotations
        if self.options.rotate != 0:
            self.image = self.image.rotate(self.options.rotate, expand=True)
            if self.options.verbose:
                console.print(f"  Rotated {self.options.rotate} degrees")
                
        # Apply flips
        if self.options.flip_horizontal:
            self.image = self.image.transpose(Image.FLIP_LEFT_RIGHT)
            if self.options.verbose:
                console.print("  Flipped horizontally")
                
        if self.options.flip_vertical:
            self.image = self.image.transpose(Image.FLIP_TOP_BOTTOM)
            if self.options.verbose:
                console.print("  Flipped vertically")
                
        # Resize to display dimensions with padding
        target_width = DISPLAY_WIDTH - (2 * self.options.padding)
        target_height = DISPLAY_HEIGHT - (2 * self.options.padding)
        
        # Calculate scaling while maintaining aspect ratio
        img_width, img_height = self.image.size
        width_ratio = target_width / img_width
        height_ratio = target_height / img_height
        scale_ratio = min(width_ratio, height_ratio)
        
        new_width = int(img_width * scale_ratio)
        new_height = int(img_height * scale_ratio)
        
        # Resize image
        self.image = self.image.resize((new_width, new_height), Image.Resampling.LANCZOS)
        
        # Create new image with padding
        self.processed_image = Image.new('L', (DISPLAY_WIDTH, DISPLAY_HEIGHT), 
                                        color=255 if self.options.padding_color == "white" else 0)
        
        # Calculate position to center the image
        x_offset = (DISPLAY_WIDTH - new_width) // 2
        y_offset = (DISPLAY_HEIGHT - new_height) // 2
        
        # Paste resized image
        self.processed_image.paste(self.image, (x_offset, y_offset))
        
        if self.options.verbose:
            console.print(f"  Resized to {self.processed_image.size}")
            console.print(f"  Padding: {self.options.padding} pixels ({self.options.padding_color})")
            
    def convert_to_monochrome(self):
        """Convert grayscale image to 1-bit monochrome."""
        if self.options.verbose:
            console.print("[cyan]Converting to monochrome...[/cyan]")
            
        # Apply threshold
        if self.options.dither:
            # Floyd-Steinberg dithering
            self.processed_image = self.processed_image.convert('1', dither=Image.Dither.FLOYDSTEINBERG)
            if self.options.verbose:
                console.print("  Applied Floyd-Steinberg dithering")
        else:
            # Simple threshold
            threshold = self.options.threshold
            if self.options.invert:
                # Invert threshold logic
                self.processed_image = self.processed_image.point(lambda x: 0 if x > threshold else 255, '1')
            else:
                self.processed_image = self.processed_image.point(lambda x: 255 if x > threshold else 0, '1')
                
            if self.options.verbose:
                console.print(f"  Applied threshold: {threshold}")
                console.print(f"  Inverted: {self.options.invert}")
                
    def generate_binary_data(self):
        """Generate binary data in display format."""
        if self.options.verbose:
            console.print("[cyan]Generating binary data...[/cyan]")
            
        # Convert to numpy array for faster processing
        img_array = np.array(self.processed_image, dtype=np.uint8)
        
        # Ensure binary (0 or 255)
        img_array = (img_array > 128).astype(np.uint8)
        
        # Pack bits into bytes (MSB first)
        binary_data = bytearray()
        
        for y in range(DISPLAY_HEIGHT):
            row_start = y * DISPLAY_WIDTH
            for x in range(0, DISPLAY_WIDTH, 8):
                # Get 8 pixels
                byte_val = 0
                for bit in range(8):
                    if x + bit < DISPLAY_WIDTH:
                        pixel = img_array[y, x + bit]
                        if pixel:  # Black pixel
                            byte_val |= (1 << (7 - bit))  # MSB first
                binary_data.append(byte_val)
                
        self.binary_data = bytes(binary_data)
        
        if self.options.verbose:
            console.print(f"  Generated {len(self.binary_data)} bytes")
            console.print(f"  Expected size: {TOTAL_BYTES} bytes")
            
            # Calculate statistics
            black_pixels = np.sum(img_array)
            white_pixels = DISPLAY_WIDTH * DISPLAY_HEIGHT - black_pixels
            black_percentage = (black_pixels / (DISPLAY_WIDTH * DISPLAY_HEIGHT)) * 100
            
            console.print(f"  Black pixels: {black_pixels} ({black_percentage:.1f}%)")
            console.print(f"  White pixels: {white_pixels} ({100 - black_percentage:.1f}%)")
            
    def save_output(self):
        """Save converted image in specified format."""
        if self.options.verbose:
            console.print(f"[cyan]Saving output to {self.options.output_path}...[/cyan]")
            
        output_path = self.options.output_path
        
        if self.options.output_format == 'raw':
            # Raw binary format
            with open(output_path, 'wb') as f:
                f.write(self.binary_data)
            console.print(f"[green]Saved raw binary data to {output_path}[/green]")
            
        elif self.options.output_format == 'c_array':
            # C array format
            with open(output_path, 'w') as f:
                f.write(f"// Generated by SES-imagotag Image Converter\n")
                f.write(f"// Source: {self.options.input_path.name}\n")
                f.write(f"// Size: {DISPLAY_WIDTH}x{DISPLAY_HEIGHT}\n")
                f.write(f"// Date: {datetime.now().isoformat()}\n\n")
                f.write(f"const uint8_t image_data[{TOTAL_BYTES}] = {{\n")
                
                # Write data in rows
                for i in range(0, TOTAL_BYTES, 16):
                    line_bytes = self.binary_data[i:i+16]
                    hex_values = ', '.join([f'0x{b:02x}' for b in line_bytes])
                    f.write(f"    {hex_values}")
                    if i + 16 < TOTAL_BYTES:
                        f.write(",\n")
                    else:
                        f.write("\n")
                        
                f.write("};\n")
            console.print(f"[green]Saved C array to {output_path}[/green]")
            
        elif self.options.output_format == 'python_array':
            # Python array format
            with open(output_path, 'w') as f:
                f.write(f"# Generated by SES-imagotag Image Converter\n")
                f.write(f"# Source: {self.options.input_path.name}\n")
                f.write(f"# Size: {DISPLAY_WIDTH}x{DISPLAY_HEIGHT}\n")
                f.write(f"# Date: {datetime.now().isoformat()}\n\n")
                f.write(f"image_data = bytes([\n")
                
                # Write data in rows
                for i in range(0, TOTAL_BYTES, 16):
                    line_bytes = self.binary_data[i:i+16]
                    hex_values = ', '.join([f'0x{b:02x}' for b in line_bytes])
                    f.write(f"    {hex_values}")
                    if i + 16 < TOTAL_BYTES:
                        f.write(",\n")
                    else:
                        f.write("\n")
                        
                f.write("])\n")
            console.print(f"[green]Saved Python array to {output_path}[/green]")
            
        elif self.options.output_format == 'bmp':
            # BMP format (monochrome)
            self.processed_image.save(output_path, 'BMP')
            console.print(f"[green]Saved BMP to {output_path}[/green]")
            
        elif self.options.output_format == 'png':
            # PNG format
            self.processed_image.save(output_path, 'PNG')
            console.print(f"[green]Saved PNG to {output_path}[/green]")
            
        else:
            console.print(f"[red]Unknown output format: {self.options.output_format}[/red]")
            raise ValueError(f"Unknown output format: {self.options.output_format}")
            
    def preview_image(self):
        """Display preview of converted image."""
        if not self.processed_image:
            console.print("[yellow]No processed image to preview[/yellow]")
            return
            
        # Create ASCII preview
        console.print("\n[bold cyan]Image Preview:[/bold cyan]")
        console.print(f"Size: {DISPLAY_WIDTH}×{DISPLAY_HEIGHT}")
        console.print(f"Format: 1-bit monochrome")
        
        # Create small ASCII representation
        ascii_width = 80
        ascii_height = 40
        preview = self.processed_image.resize((ascii_width, ascii_height), Image.Resampling.NEAREST)
        
        ascii_chars = ['  ', '██']
        
        # Create ASCII art
        ascii_art = []
        for y in range(ascii_height):
            line = []
            for x in range(ascii_width):
                pixel = preview.getpixel((x, y))
                char = ascii_chars[0 if pixel > 128 else 1]
                line.append(char)
            ascii_art.append(''.join(line))
            
        # Display with border
        border = '╔' + '═' * (ascii_width * 2) + '╗\n'
        for line in ascii_art:
            border += '║' + line + '║\n'
        border += '╚' + '═' * (ascii_width * 2) + '╝'
        
        console.print(border)
        
    def run(self):
        """Run complete conversion pipeline."""
        try:
            self.load_image()
            self.preprocess_image()
            self.convert_to_monochrome()
            self.generate_binary_data()
            
            if self.options.preview:
                self.preview_image()
                
            self.save_output()
            
            console.print("[bold green]✓ Conversion completed successfully![/bold green]")
            
        except Exception as e:
            console.print(f"[bold red]✗ Conversion failed: {e}[/bold red]")
            raise

def create_test_pattern():
    """Create test pattern for display testing."""
    console.print("[cyan]Creating test pattern...[/cyan]")
    
    # Create new image
    img = Image.new('L', (DISPLAY_WIDTH, DISPLAY_HEIGHT), color=255)
    draw = ImageDraw.Draw(img)
    
    # Draw border
    draw.rectangle([0, 0, DISPLAY_WIDTH-1, DISPLAY_HEIGHT-1], outline=0, width=1)
    
    # Draw grid
    grid_spacing = 32
    for x in range(0, DISPLAY_WIDTH, grid_spacing):
        draw.line([(x, 0), (x, DISPLAY_HEIGHT-1)], fill=0, width=1)
    for y in range(0, DISPLAY_HEIGHT, grid_spacing):
        draw.line([(0, y), (DISPLAY_WIDTH-1, y)], fill=0, width=1)
        
    # Draw test patterns
    # Checkerboard
    checker_size = 16
    for y in range(0, DISPLAY_HEIGHT, checker_size):
        for x in range(0, DISPLAY_WIDTH, checker_size):
            if (x // checker_size + y // checker_size) % 2 == 0:
                draw.rectangle([x, y, x+checker_size-1, y+checker_size-1], fill=0)
                
    # Gradient (top to bottom)
    for y in range(DISPLAY_HEIGHT):
        gray_value = int((y / DISPLAY_HEIGHT) * 255)
        draw.line([(0, y), (DISPLAY_WIDTH//4, y)], fill=gray_value, width=1)
        
    # Text
    try:
        # Try to load a font
        font = ImageFont.load_default()
        draw.text((DISPLAY_WIDTH//2, 10), "SES-imagotag", fill=0, font=font)
        draw.text((DISPLAY_WIDTH//2, 30), f"{DISPLAY_WIDTH}×{DISPLAY_HEIGHT}", fill=0, font=font)
        draw.text((DISPLAY_WIDTH//2, 50), "Test Pattern", fill=0, font=font)
    except:
        # Fallback if font loading fails
        pass
        
    return img

def main():
    """Main entry point."""
    parser = argparse.ArgumentParser(
        description='Convert images to SES-imagotag E300 display format (248×128 monochrome)',
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  %(prog)s input.jpg output.bin --format raw
  %(prog)s input.png output.h --format c_array
  %(prog)s --test-pattern test.bmp --format bmp
  %(prog)s input.jpg output.png --threshold 150 --invert --rotate 90 --preview
        """
    )
    
    # Input/output
    parser.add_argument('input', nargs='?', help='Input image file')
    parser.add_argument('output', nargs='?', help='Output file')
    
    # Conversion options
    parser.add_argument('--format', '-f', choices=['raw', 'c_array', 'python_array', 'bmp', 'png'],
                       default='raw', help='Output format (default: raw)')
    parser.add_argument('--threshold', '-t', type=int, default=128,
                       help='Threshold value for black/white conversion (0-255, default: 128)')
    parser.add_argument('--invert', '-i', action='store_true',
                       help='Invert black/white')
    parser.add_argument('--rotate', '-r', type=int, default=0,
                       help='Rotate image by degrees (0, 90, 180, 270)')
    parser.add_argument('--flip-horizontal', action='store_true',
                       help='Flip image horizontally')
    parser.add_argument('--flip-vertical', action='store_true',
                       help='Flip image vertically')
    parser.add_argument('--padding', '-p', type=int, default=0,
                       help='Padding around image in pixels')
    parser.add_argument('--padding-color', choices=['white', 'black'],
                       default='white', help='Padding color')
    parser.add_argument('--dither', '-d', action='store_true',
                       help='Use Floyd-Steinberg dithering')
    parser.add_argument('--preview', action='store_true',
                       help='Show ASCII preview of converted image')
    parser.add_argument('--verbose', '-v', action='store_true',
                       help='Verbose output')
    
    # Special modes
    parser.add_argument('--test-pattern', action='store_true',
                       help='Generate test pattern instead of converting input')
    parser.add_argument('--list-formats', action='store_true',
                       help='List supported formats and exit')
    
    args = parser.parse_args()
    
    # List formats
    if args.list_formats:
        table = Table(title="Supported Output Formats", show_header=True)
        table.add_column("Format", style="cyan")
        table.add_column("Description", style="green")
        table.add_column("Extension", style="yellow")
        
        formats = [
            ("raw", "Raw binary data (packed bits)", ".bin"),
            ("c_array", "C source code array", ".h, .c"),
            ("python_array", "Python bytes array", ".py"),
            ("bmp", "Windows Bitmap", ".bmp"),
            ("png", "Portable Network Graphics", ".png"),
        ]
        
        for fmt, desc, ext in formats:
            table.add_row(fmt, desc, ext)
            
        console.print(table)
        return
        
    # Check arguments
    if args.test_pattern:
        if not args.output:
            console.print("[red]Error: Output file required for test pattern[/red]")
            parser.print_help()
            sys.exit(1)
            
        # Create test pattern
        test_image = create_test_pattern()
        test_image.save(args.output)
        console.print(f"[green]Test pattern saved to {args.output}[/green]")
        return
        
    if not args.input or not args.output:
        console.print("[red]Error: Input and output files required[/red]")
        parser.print_help()
        sys.exit(1)
        
    # Create options
    options = ConversionOptions(
        input_path=Path(args.input),
        output_path=Path(args.output),
        output_format=args.format,
        threshold=args.threshold,
        invert=args.invert,
        rotate=args.rotate,
        flip_horizontal=args.flip_horizontal,
        flip_vertical=args.flip_vertical,
        padding=args.padding,
        padding_color=args.padding_color,
        dither=args.dither,
        preview=args.preview,
        verbose=args.verbose,
    )
    
    # Run converter
    try:
        converter = ImageConverter(options)
        converter.run()
    except Exception as e:
        console.print(f"[bold red]Error: {e}[/bold red]")
        sys.exit(1)

if __name__ == "__main__":
    main()