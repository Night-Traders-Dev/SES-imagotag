#!/usr/bin/env python3
"""
BLE Console for SES-imagotag E300

Interactive console for exploring and testing BLE devices.
Allows detailed examination of services, characteristics, and descriptors.
"""

import asyncio
import json
import sys
from datetime import datetime
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple, Any
from enum import Enum
import struct

import click
from bleak import BleakClient, BleakScanner
from bleak.backends.device import BLEDevice
from bleak.backends.characteristic import BleakGATTCharacteristic
from bleak.backends.descriptor import BleakGATTDescriptor
from bleak.backends.service import BleakGATTService
from rich.console import Console
from rich.table import Table
from rich.panel import Panel
from rich.layout import Layout
from rich.live import Live
from rich.text import Text
from rich.columns import Columns
from rich.prompt import Prompt, Confirm, IntPrompt
from rich.syntax import Syntax
from rich.box import ROUNDED

# Configure console
console = Console()

class BLEConsole:
    """Interactive BLE exploration console."""
    
    def __init__(self):
        self.client: Optional[BleakClient] = None
        self.device: Optional[BLEDevice] = None
        self.services: List[BleakGATTService] = []
        self.characteristics: Dict[str, BleakGATTCharacteristic] = {}
        self.descriptors: Dict[str, BleakGATTDescriptor] = {}
        self.notification_callbacks: Dict[str, callable] = {}
        self.session_log: List[Dict] = []
        self.is_connected = False
        
    def print_banner(self):
        """Print application banner."""
        banner = Text()
        banner.append("╔══════════════════════════════════════════════════════════╗\n", style="bold cyan")
        banner.append("║            SES-imagotag E300 BLE Console                ║\n", style="bold yellow")
        banner.append("║            Interactive BLE Exploration Tool             ║\n", style="bold yellow")
        banner.append("╚══════════════════════════════════════════════════════════╝\n", style="bold cyan")
        console.print(banner)
        
    def print_help(self):
        """Print command help."""
        help_text = Text()
        help_text.append("Device Commands:\n", style="bold")
        help_text.append("  [s]can          - Scan for devices\n")
        help_text.append("  [c]onnect <idx> - Connect to device\n")
        help_text.append("  [d]isconnect    - Disconnect from device\n")
        help_text.append("  [i]nfo          - Show device information\n")
        
        help_text.append("\nService Commands:\n", style="bold")
        help_text.append("  [l]ist          - List services\n")
        help_text.append("  [v]iew <idx>    - View service details\n")
        
        help_text.append("\nCharacteristic Commands:\n", style="bold")
        help_text.append("  [r]ead <idx>    - Read characteristic value\n")
        help_text.append("  [w]rite <idx>   - Write to characteristic\n")
        help_text.append("  [n]otify <idx>  - Toggle notifications\n")
        help_text.append("  [p]rops <idx>   - Show characteristic properties\n")
        
        help_text.append("\nSession Commands:\n", style="bold")
        help_text.append("  [h]istory       - Show command history\n")
        help_text.append("  [e]xport        - Export session log\n")
        help_text.append("  [c]lear         - Clear session log\n")
        
        help_text.append("\nGeneral Commands:\n", style="bold")
        help_text.append("  [h]elp          - Show this help\n")
        help_text.append("  [q]uit          - Exit application\n")
        
        console.print(Panel(help_text, title="Help", border_style="blue"))
        
    async def scan_devices(self) -> List[BLEDevice]:
        """Scan for BLE devices."""
        console.print("[bold green]Scanning for BLE devices...[/bold green]")
        console.print("[dim]Press Ctrl+C to stop scanning[/dim]")
        
        devices = []
        
        def detection_callback(device: BLEDevice, advertisement_data):
            if device not in devices:
                devices.append(device)
                
                # Update display
                console.print(f"[cyan]Found:[/cyan] {device.address} - {device.name or 'Unknown'} (RSSI: {advertisement_data.rssi} dBm)")
                
        try:
            scanner = BleakScanner(detection_callback=detection_callback)
            await scanner.start()
            await asyncio.sleep(10)  # Scan for 10 seconds
            await scanner.stop()
            
        except KeyboardInterrupt:
            console.print("\n[yellow]Scan stopped by user[/yellow]")
            await scanner.stop()
            
        console.print(f"\n[bold green]Found {len(devices)} devices[/bold green]")
        return devices
        
    def display_devices(self, devices: List[BLEDevice]):
        """Display list of devices in a table."""
        table = Table(title="Discovered Devices", show_header=True)
        table.add_column("#", style="dim", width=4)
        table.add_column("Address", style="cyan", width=18)
        table.add_column("Name", style="green", width=20)
        table.add_column("RSSI", style="yellow", width=8)
        
        for i, device in enumerate(devices):
            table.add_row(
                str(i),
                device.address,
                device.name or "Unknown",
                "N/A"  # RSSI not available in device object directly
            )
            
        console.print(table)
        
    async def connect_to_device(self, device: BLEDevice):
        """Connect to a BLE device."""
        console.print(f"[bold yellow]Connecting to {device.address}...[/bold yellow]")
        
        try:
            self.client = BleakClient(device)
            await self.client.connect()
            self.is_connected = True
            self.device = device
            
            # Get services
            self.services = await self.client.get_services()
            
            # Build characteristic and descriptor maps
            for service in self.services:
                for char in service.characteristics:
                    self.characteristics[char.uuid] = char
                    for desc in char.descriptors:
                        self.descriptors[desc.uuid] = desc
                        
            console.print(f"[green]✓ Connected to {device.address}[/green]")
            console.print(f"[dim]Services: {len(self.services)}[/dim]")
            console.print(f"[dim]Characteristics: {len(self.characteristics)}[/dim]")
            console.print(f"[dim]Descriptors: {len(self.descriptors)}[/dim]")
            
            # Log connection
            self._log_command("connect", f"Connected to {device.address}")
            
        except Exception as e:
            console.print(f"[red]Connection error: {e}[/red]")
            self.client = None
            self.is_connected = False
            
    async def disconnect(self):
        """Disconnect from current device."""
        if self.client and self.is_connected:
            console.print("[yellow]Disconnecting...[/yellow]")
            await self.client.disconnect()
            self.is_connected = False
            self.client = None
            self.device = None
            self.services.clear()
            self.characteristics.clear()
            self.descriptors.clear()
            console.print("[green]✓ Disconnected[/green]")
            
            # Log disconnection
            self._log_command("disconnect", "Disconnected from device")
        else:
            console.print("[yellow]Not connected to any device[/yellow]")
            
    def show_device_info(self):
        """Show information about connected device."""
        if not self.device or not self.is_connected:
            console.print("[yellow]Not connected to any device[/yellow]")
            return
            
        info = Text()
        info.append(f"Address: {self.device.address}\n", style="bold cyan")
        info.append(f"Name: {self.device.name or 'Unknown'}\n")
        info.append(f"Connected: {'Yes' if self.is_connected else 'No'}\n")
        info.append(f"\n[bold]Services:[/bold] {len(self.services)}\n")
        info.append(f"[bold]Characteristics:[/bold] {len(self.characteristics)}\n")
        info.append(f"[bold]Descriptors:[/bold] {len(self.descriptors)}\n")
        
        console.print(Panel(info, title="Device Information", border_style="green"))
        
    def list_services(self):
        """List all services."""
        if not self.services:
            console.print("[yellow]No services available[/yellow]")
            return
            
        table = Table(title="Services", show_header=True)
        table.add_column("#", style="dim", width=4)
        table.add_column("UUID", style="cyan", width=36)
        table.add_column("Description", style="green", width=30)
        table.add_column("Chars", style="yellow", width=6)
        
        for i, service in enumerate(self.services):
            table.add_row(
                str(i),
                str(service.uuid),
                service.description or "Unknown",
                str(len(service.characteristics))
            )
            
        console.print(table)
        
    def view_service(self, service_index: int):
        """View detailed information about a service."""
        if service_index >= len(self.services):
            console.print(f"[red]Error: Service index {service_index} out of range[/red]")
            return
            
        service = self.services[service_index]
        
        details = Text()
        details.append(f"Service Index: {service_index}\n", style="bold")
        details.append(f"UUID: {service.uuid}\n", style="cyan")
        details.append(f"Description: {service.description or 'Unknown'}\n")
        details.append(f"Handle: {service.handle}\n")
        details.append(f"\n[bold]Characteristics: {len(service.characteristics)}[/bold]\n")
        
        # List characteristics in this service
        for i, char in enumerate(service.characteristics):
            details.append(f"\n  Characteristic {i}:\n")
            details.append(f"    UUID: {char.uuid}\n")
            details.append(f"    Description: {char.description or 'Unknown'}\n")
            details.append(f"    Properties: {', '.join(char.properties)}\n")
            details.append(f"    Handle: {char.handle}\n")
            
            # List descriptors
            if char.descriptors:
                details.append(f"    Descriptors: {len(char.descriptors)}\n")
                for desc in char.descriptors:
                    details.append(f"      - {desc.uuid}\n")
                    
        console.print(Panel(details, title=f"Service Details", border_style="blue"))
        
    async def read_characteristic(self, char_uuid: str):
        """Read value from characteristic."""
        if not self.is_connected or not self.client:
            console.print("[red]Error: Not connected[/red]")
            return
            
        try:
            value = await self.client.read_gatt_char(char_uuid)
            
            # Display value in multiple formats
            console.print(f"[green]✓ Read {len(value)} bytes from {char_uuid}[/green]")
            
            # Hex dump
            hex_dump = self._format_hex_dump(value)
            console.print(Panel(hex_dump, title="Hex Dump", border_style="cyan"))
            
            # ASCII representation
            ascii_repr = self._format_ascii(value)
            console.print(Panel(ascii_repr, title="ASCII", border_style="yellow"))
            
            # Try to interpret as various data types
            interpretations = self._interpret_data(value)
            if interpretations:
                console.print(Panel(interpretations, title="Interpretations", border_style="green"))
                
            # Log the read
            self._log_command("read", f"Read {char_uuid}: {value.hex()}")
            
        except Exception as e:
            console.print(f"[red]Read error: {e}[/red]")
            
    async def write_characteristic(self, char_uuid: str, data: bytes, response: bool = False):
        """Write value to characteristic."""
        if not self.is_connected or not self.client:
            console.print("[red]Error: Not connected[/red]")
            return
            
        try:
            await self.client.write_gatt_char(char_uuid, data, response=response)
            console.print(f"[green]✓ Wrote {len(data)} bytes to {char_uuid}[/green]")
            
            # Log the write
            self._log_command("write", f"Write {char_uuid}: {data.hex()}")
            
        except Exception as e:
            console.print(f"[red]Write error: {e}[/red]")
            
    async def toggle_notifications(self, char_uuid: str):
        """Toggle notifications for a characteristic."""
        if not self.is_connected or not self.client:
            console.print("[red]Error: Not connected[/red]")
            return
            
        try:
            if char_uuid in self.notification_callbacks:
                # Stop notifications
                await self.client.stop_notify(char_uuid)
                del self.notification_callbacks[char_uuid]
                console.print(f"[yellow]Notifications stopped for {char_uuid}[/yellow]")
                self._log_command("notify", f"Stopped notifications for {char_uuid}")
            else:
                # Start notifications
                def notification_callback(sender: int, data: bytearray):
                    console.print(f"\n[cyan]Notification from {char_uuid}:[/cyan]")
                    console.print(f"[dim]{self._format_hex_dump(data)}[/dim]")
                    
                await self.client.start_notify(char_uuid, notification_callback)
                self.notification_callbacks[char_uuid] = notification_callback
                console.print(f"[green]✓ Notifications started for {char_uuid}[/green]")
                console.print("[dim]Notifications will appear below[/dim]")
                self._log_command("notify", f"Started notifications for {char_uuid}")
                
        except Exception as e:
            console.print(f"[red]Notification error: {e}[/red]")
            
    def show_properties(self, char_uuid: str):
        """Show properties of a characteristic."""
        if char_uuid not in self.characteristics:
            console.print(f"[red]Error: Characteristic {char_uuid} not found[/red]")
            return
            
        char = self.characteristics[char_uuid]
        
        properties = Text()
        properties.append(f"Characteristic: {char_uuid}\n", style="bold cyan")
        properties.append(f"Description: {char.description or 'Unknown'}\n")
        properties.append(f"Handle: {char.handle}\n")
        properties.append(f"\n[bold]Properties:[/bold]\n")
        
        for prop in char.properties:
            properties.append(f"  • {prop}\n")
            
        if char.descriptors:
            properties.append(f"\n[bold]Descriptors:[/bold] {len(char.descriptors)}\n")
            for desc in char.descriptors:
                properties.append(f"  • {desc.uuid}\n")
                
        console.print(Panel(properties, title="Characteristic Properties", border_style="magenta"))
        
    def show_history(self):
        """Show command history."""
        if not self.session_log:
            console.print("[yellow]No commands in history[/yellow]")
            return
            
        table = Table(title="Command History", show_header=True)
        table.add_column("Time", style="dim", width=12)
        table.add_column("Command", style="cyan", width=15)
        table.add_column("Details", style="green")
        
        for entry in self.session_log[-20:]:  # Show last 20 entries
            table.add_row(
                entry['time'].strftime("%H:%M:%S"),
                entry['command'],
                entry['details'][:50] + "..." if len(entry['details']) > 50 else entry['details']
            )
            
        console.print(table)
        
    def export_log(self, filename: Optional[str] = None):
        """Export session log to JSON file."""
        if not filename:
            timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
            filename = f"ble_session_{timestamp}.json"
            
        export_data = {
            'metadata': {
                'tool': 'SES-imagotag BLE Console',
                'version': '1.0.0',
                'export_time': datetime.now().isoformat(),
                'device': self.device.address if self.device else None,
                'command_count': len(self.session_log)
            },
            'session_log': [
                {
                    'time': entry['time'].isoformat(),
                    'command': entry['command'],
                    'details': entry['details']
                }
                for entry in self.session_log
            ]
        }
        
        try:
            with open(filename, 'w') as f:
                json.dump(export_data, f, indent=2)
            console.print(f"[green]Session log exported to {filename}[/green]")
        except Exception as e:
            console.print(f"[red]Export error: {e}[/red]")
            
    def clear_log(self):
        """Clear session log."""
        self.session_log.clear()
        console.print("[green]Session log cleared[/green]")
        
    def _log_command(self, command: str, details: str):
        """Log a command to session history."""
        self.session_log.append({
            'time': datetime.now(),
            'command': command,
            'details': details
        })
        
    def _format_hex_dump(self, data: bytes, bytes_per_line: int = 16) -> str:
        """Format bytes as hex dump."""
        lines = []
        for i in range(0, len(data), bytes_per_line):
            chunk = data[i:i + bytes_per_line]
            hex_part = ' '.join([f'{b:02x}' for b in chunk])
            ascii_part = ''.join([chr(b) if 32 <= b < 127 else '.' for b in chunk])
            lines.append(f"{i:04x}:  {hex_part:<{bytes_per_line*3}}  {ascii_part}")
        return '\n'.join(lines)
        
    def _format_ascii(self, data: bytes) -> str:
        """Format bytes as ASCII string."""
        try:
            return data.decode('utf-8', errors='replace')
        except:
            return "Binary data (non-ASCII)"
            
    def _interpret_data(self, data: bytes) -> Optional[str]:
        """Try to interpret data as various types."""
        interpretations = []
        
        # Try as integers
        if len(data) == 1:
            interpretations.append(f"uint8_t: {data[0]}")
            interpretations.append(f"int8_t: {struct.unpack('b', data)[0]}")
        elif len(data) == 2:
            interpretations.append(f"uint16_t: {struct.unpack('H', data)[0]}")
            interpretations.append(f"int16_t: {struct.unpack('h', data)[0]}")
        elif len(data) == 4:
            interpretations.append(f"uint32_t: {struct.unpack('I', data)[0]}")
            interpretations.append(f"int32_t: {struct.unpack('i', data)[0]}")
            interpretations.append(f"float: {struct.unpack('f', data)[0]:.6f}")
            
        # Try as string
        try:
            as_str = data.decode('utf-8').strip()
            if as_str:
                interpretations.append(f"String: '{as_str}'")
        except:
            pass
            
        if interpretations:
            return '\n'.join(interpretations)
        return None
        
    async def interactive_mode(self):
        """Run interactive mode with command loop."""
        self.print_banner()
        self.print_help()
        
        devices: List[BLEDevice] = []
        
        while True:
            try:
                command = Prompt.ask("\n[bold cyan]Command[/bold cyan]").strip().lower()
                
                if command in ['s', 'scan']:
                    devices = await self.scan_devices()
                    self.display_devices(devices)
                    
                elif command.startswith('c ') or command.startswith('connect '):
                    if not devices:
                        console.print("[yellow]Scan for devices first[/yellow]")
                        continue
                        
                    parts = command.split(' ', 1)
                    if len(parts) > 1:
                        try:
                            idx = int(parts[1])
                            if 0 <= idx < len(devices):
                                await self.connect_to_device(devices[idx])
                            else:
                                console.print(f"[red]Invalid device index {idx}[/red]")
                        except ValueError:
                            console.print("[red]Invalid device index[/red]")
                    else:
                        console.print("[red]Usage: connect <index>[/red]")
                        
                elif command in ['d', 'disconnect']:
                    await self.disconnect()
                    
                elif command in ['i', 'info']:
                    self.show_device_info()
                    
                elif command in ['l', 'list']:
                    self.list_services()
                    
                elif command.startswith('v ') or command.startswith('view '):
                    parts = command.split(' ', 1)
                    if len(parts) > 1:
                        try:
                            idx = int(parts[1])
                            self.view_service(idx)
                        except ValueError:
                            console.print("[red]Invalid service index[/red]")
                    else:
                        console.print("[red]Usage: view <index>[/red]")
                        
                elif command.startswith('r ') or command.startswith('read '):
                    if not self.is_connected:
                        console.print("[yellow]Not connected to a device[/yellow]")
                        continue
                        
                    parts = command.split(' ', 1)
                    if len(parts) > 1:
                        char_uuid = parts[1]
                        await self.read_characteristic(char_uuid)
                    else:
                        console.print("[red]Usage: read <uuid>[/red]")
                        
                elif command.startswith('w ') or command.startswith('write '):
                    if not self.is_connected:
                        console.print("[yellow]Not connected to a device[/yellow]")
                        continue
                        
                    parts = command.split(' ', 2)
                    if len(parts) >= 3:
                        char_uuid = parts[1]
                        data_str = parts[2]
                        
                        # Parse data (hex or string)
                        if data_str.startswith('0x'):
                            # Hex data
                            data = bytes.fromhex(data_str[2:])
                        else:
                            # String data
                            data = data_str.encode('utf-8')
                            
                        await self.write_characteristic(char_uuid, data)
                    else:
                        console.print("[red]Usage: write <uuid> <data>[/red]")
                        
                elif command.startswith('n ') or command.startswith('notify '):
                    if not self.is_connected:
                        console.print("[yellow]Not connected to a device[/yellow]")
                        continue
                        
                    parts = command.split(' ', 1)
                    if len(parts) > 1:
                        char_uuid = parts[1]
                        await self.toggle_notifications(char_uuid)
                    else:
                        console.print("[red]Usage: notify <uuid>[/red]")
                        
                elif command.startswith('p ') or command.startswith('props '):
                    if not self.is_connected:
                        console.print("[yellow]Not connected to a device[/yellow]")
                        continue
                        
                    parts = command.split(' ', 1)
                    if len(parts) > 1:
                        char_uuid = parts[1]
                        self.show_properties(char_uuid)
                    else:
                        console.print("[red]Usage: props <uuid>[/red]")
                        
                elif command in ['h', 'history']:
                    self.show_history()
                    
                elif command in ['e', 'export']:
                    filename = Prompt.ask("Export filename", default="")
                    self.export_log(filename if filename else None)
                    
                elif command in ['c', 'clear']:
                    self.clear_log()
                    
                elif command in ['h', 'help']:
                    self.print_help()
                    
                elif command in ['q', 'quit', 'exit']:
                    # Disconnect if connected
                    if self.is_connected:
                        await self.disconnect()
                    console.print("[bold yellow]Goodbye![/bold yellow]")
                    break
                    
                else:
                    console.print("[red]Unknown command. Type 'help' for available commands.[/red]")
                    
            except KeyboardInterrupt:
                console.print("\n[yellow]Interrupted[/yellow]")
                continue
            except Exception as e:
                console.print(f"[red]Error: {e}[/red]")
                
@click.command()
@click.option('--device', '-d', help='Device address to connect to')
@click.option('--scan-timeout', '-t', default=10, help='Scan timeout in seconds')
@click.option('--export', '-e', 'export_file', help='Export session log to file')
@click.option('--quiet', '-q', is_flag=True, help='Quiet mode')
def main(device: Optional[str], scan_timeout: int, export_file: Optional[str], quiet: bool):
    """
    SES-imagotag E300 BLE Console
    
    Interactive tool for exploring and testing BLE devices.
    Connect to devices, examine services, read/write characteristics,
    and log all interactions for analysis.
    """
    try:
        console = Console(quiet=quiet)
        
        if device:
            # Connect directly to specified device
            console.print(f"[bold green]Connecting to {device}...[/bold green]")
            # Implementation would go here
        else:
            # Run interactive mode
            ble_console = BLEConsole()
            asyncio.run(ble_console.interactive_mode())
            
            if export_file:
                ble_console.export_log(export_file)
                
    except KeyboardInterrupt:
        console.print("\n[yellow]Program interrupted by user[/yellow]")
    except Exception as e:
        console.print(f"[red]Error: {e}[/red]")
        sys.exit(1)

if __name__ == "__main__":
    main()