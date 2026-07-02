#!/usr/bin/env python3
"""
BLE Scanner for SES-imagotag E300

A professional BLE scanning and analysis tool for reverse engineering
the SES-imagotag E300 device. Features rich terminal UI, filtering,
and detailed protocol analysis.
"""

import asyncio
import json
import logging
import sys
from datetime import datetime
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple

import click
from bleak import BleakScanner, BleakClient
from bleak.backends.device import BLEDevice
from bleak.backends.scanner import AdvertisementData
from rich.console import Console
from rich.table import Table
from rich.panel import Panel
from rich.layout import Layout
from rich.live import Live
from rich.text import Text
from rich.columns import Columns
from rich.prompt import Prompt, Confirm

# Configure logging
logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s - %(name)s - %(levelname)s - %(message)s"
)
logger = logging.getLogger(__name__)

class BLEScanner:
    """Professional BLE scanner with rich terminal interface."""
    
    def __init__(self, scan_timeout: int = 30):
        self.scan_timeout = scan_timeout
        self.console = Console()
        self.devices: Dict[str, BLEDevice] = {}
        self.advertisement_data: Dict[str, AdvertisementData] = {}
        self.scan_results: List[Dict] = []
        
    def print_banner(self):
        """Print application banner."""
        banner = Text()
        banner.append("╔══════════════════════════════════════════════════════════╗\n", style="bold cyan")
        banner.append("║                 SES-imagotag E300 BLE Scanner            ║\n", style="bold yellow")
        banner.append("║                  Reverse Engineering Toolkit             ║\n", style="bold yellow")
        banner.append("╚══════════════════════════════════════════════════════════╝\n", style="bold cyan")
        self.console.print(banner)
        
    def print_help(self):
        """Print command help."""
        help_text = Text()
        help_text.append("Commands:\n", style="bold")
        help_text.append("  [s]can          - Start scanning for devices\n")
        help_text.append("  [f]ilter <name> - Filter devices by name\n")
        help_text.append("  [d]etails <idx> - Show detailed information for device\n")
        help_text.append("  [c]onnect <idx> - Connect to device and explore services\n")
        help_text.append("  [e]xport        - Export scan results to JSON\n")
        help_text.append("  [q]uit          - Exit application\n")
        self.console.print(Panel(help_text, title="Help", border_style="blue"))
        
    def detection_callback(self, device: BLEDevice, advertisement_data: AdvertisementData):
        """Callback for device detection."""
        if device.address not in self.devices:
            self.devices[device.address] = device
            self.advertisement_data[device.address] = advertisement_data
            
            # Add to scan results
            result = {
                'address': device.address,
                'name': device.name or 'Unknown',
                'rssi': advertisement_data.rssi,
                'timestamp': datetime.now().isoformat(),
                'advertisement_data': {
                    'local_name': advertisement_data.local_name,
                    'manufacturer_data': {
                        hex(key): value.hex() 
                        for key, value in advertisement_data.manufacturer_data.items()
                    },
                    'service_uuids': [str(uuid) for uuid in advertisement_data.service_uuids],
                    'service_data': {
                        str(key): value.hex() 
                        for key, value in advertisement_data.service_data.items()
                    },
                    'tx_power': advertisement_data.tx_power,
                }
            }
            self.scan_results.append(result)
            
            # Update live display if active
            self._update_live_display()
            
    def _update_live_display(self):
        """Update the live display with current scan results."""
        if hasattr(self, 'live') and self.live.is_started:
            self.live.update(self._create_scan_table())
            
    def _create_scan_table(self) -> Table:
        """Create a table of scan results."""
        table = Table(title="BLE Devices", show_header=True, header_style="bold magenta")
        table.add_column("#", style="dim", width=4)
        table.add_column("Address", style="cyan", width=18)
        table.add_column("Name", style="green", width=20)
        table.add_column("RSSI", style="yellow", width=8)
        table.add_column("Services", width=30)
        table.add_column("Manufacturer", width=20)
        
        for i, (addr, device) in enumerate(self.devices.items()):
            adv_data = self.advertisement_data.get(addr)
            
            # Truncate name if too long
            name = device.name or "Unknown"
            if len(name) > 18:
                name = name[:15] + "..."
                
            # Format services
            services = ""
            if adv_data and adv_data.service_uuids:
                services = ", ".join([uuid[:8] for uuid in adv_data.service_uuids])
                if len(services) > 27:
                    services = services[:24] + "..."
                    
            # Format manufacturer data
            manufacturer = ""
            if adv_data and adv_data.manufacturer_data:
                for key in adv_data.manufacturer_data.keys():
                    manufacturer = f"{key:#06x}"
                    break
                    
            table.add_row(
                str(i),
                addr,
                name,
                str(adv_data.rssi if adv_data else "N/A"),
                services,
                manufacturer
            )
            
        return table
        
    async def scan(self):
        """Perform BLE scan."""
        self.devices.clear()
        self.advertisement_data.clear()
        self.scan_results.clear()
        
        self.console.print("[bold green]Starting BLE scan...[/bold green]")
        self.console.print(f"[dim]Scan timeout: {self.scan_timeout} seconds[/dim]")
        
        # Create live display
        with Live(self._create_scan_table(), refresh_per_second=4) as self.live:
            scanner = BleakScanner(detection_callback=self.detection_callback)
            await scanner.start()
            await asyncio.sleep(self.scan_timeout)
            await scanner.stop()
            
        self.console.print(f"\n[bold green]Scan complete. Found {len(self.devices)} devices.[/bold green]")
        
    def show_device_details(self, device_index: int):
        """Show detailed information for a device."""
        if device_index >= len(self.devices):
            self.console.print(f"[red]Error: Device index {device_index} out of range[/red]")
            return
            
        addresses = list(self.devices.keys())
        address = addresses[device_index]
        device = self.devices[address]
        adv_data = self.advertisement_data.get(address)
        
        # Create detailed panel
        details = Text()
        details.append(f"Address: {device.address}\n", style="bold cyan")
        details.append(f"Name: {device.name or 'Unknown'}\n")
        details.append(f"RSSI: {adv_data.rssi if adv_data else 'N/A'} dBm\n")
        
        if adv_data:
            details.append("\n[bold]Advertisement Data:[/bold]\n")
            
            # Local name
            if adv_data.local_name:
                details.append(f"  Local Name: {adv_data.local_name}\n")
                
            # Manufacturer data
            if adv_data.manufacturer_data:
                details.append("  Manufacturer Data:\n")
                for key, value in adv_data.manufacturer_data.items():
                    details.append(f"    {key:#06x}: {value.hex()}\n")
                    
            # Service UUIDs
            if adv_data.service_uuids:
                details.append(f"  Services ({len(adv_data.service_uuids)}):\n")
                for uuid in adv_data.service_uuids:
                    details.append(f"    {uuid}\n")
                    
            # Service data
            if adv_data.service_data:
                details.append("  Service Data:\n")
                for key, value in adv_data.service_data.items():
                    details.append(f"    {key}: {value.hex()}\n")
                    
            # TX Power
            if adv_data.tx_power is not None:
                details.append(f"  TX Power: {adv_data.tx_power} dBm\n")
                
        self.console.print(Panel(details, title=f"Device Details - Index {device_index}", border_style="green"))
        
    async def connect_and_explore(self, device_index: int):
        """Connect to device and explore services."""
        if device_index >= len(self.devices):
            self.console.print(f"[red]Error: Device index {device_index} out of range[/red]")
            return
            
        addresses = list(self.devices.keys())
        address = addresses[device_index]
        device = self.devices[address]
        
        self.console.print(f"[bold yellow]Connecting to {device.address}...[/bold yellow]")
        
        try:
            async with BleakClient(device) as client:
                # Get services
                services = await client.get_services()
                
                # Create services table
                table = Table(title=f"Services - {device.address}", show_header=True)
                table.add_column("Service", style="cyan")
                table.add_column("UUID", width=36)
                table.add_column("Characteristics", style="dim")
                
                for service in services:
                    char_count = len(service.characteristics)
                    table.add_row(
                        service.description or "Unknown",
                        str(service.uuid),
                        str(char_count)
                    )
                    
                self.console.print(table)
                
                # Ask if user wants to explore characteristics
                if Confirm.ask("\nExplore characteristics?", default=False):
                    for service in services:
                        self.console.print(f"\n[bold]Service: {service.description or 'Unknown'}[/bold]")
                        self.console.print(f"UUID: {service.uuid}")
                        
                        for char in service.characteristics:
                            # Display characteristic info
                            char_info = Text()
                            char_info.append(f"  Characteristic: {char.description or 'Unknown'}\n")
                            char_info.append(f"    UUID: {char.uuid}\n")
                            char_info.append(f"    Properties: {', '.join(char.properties)}\n")
                            
                            # Try to read value if readable
                            if "read" in char.properties:
                                try:
                                    value = await client.read_gatt_char(char.uuid)
                                    char_info.append(f"    Value: {value.hex()}\n")
                                except Exception as e:
                                    char_info.append(f"    Read Error: {e}\n")
                                    
                            self.console.print(char_info)
                            
        except Exception as e:
            self.console.print(f"[red]Connection error: {e}[/red]")
            
    def export_results(self, filename: Optional[str] = None):
        """Export scan results to JSON file."""
        if not filename:
            timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
            filename = f"ble_scan_{timestamp}.json"
            
        output_path = Path(filename)
        
        # Add some metadata
        export_data = {
            'metadata': {
                'tool': 'SES-imagotag BLE Scanner',
                'version': '1.0.0',
                'export_time': datetime.now().isoformat(),
                'device_count': len(self.scan_results)
            },
            'devices': self.scan_results
        }
        
        try:
            with open(output_path, 'w') as f:
                json.dump(export_data, f, indent=2)
            self.console.print(f"[green]Results exported to {output_path}[/green]")
        except Exception as e:
            self.console.print(f"[red]Export error: {e}[/red]")
            
    async def interactive_mode(self):
        """Run interactive mode with command loop."""
        self.print_banner()
        self.print_help()
        
        while True:
            try:
                command = Prompt.ask("\n[bold cyan]Command[/bold cyan]").strip().lower()
                
                if command in ['s', 'scan']:
                    await self.scan()
                    
                elif command.startswith('f ') or command.startswith('filter '):
                    parts = command.split(' ', 1)
                    if len(parts) > 1:
                        filter_name = parts[1]
                        # Filter logic would go here
                        self.console.print(f"[yellow]Filtering for '{filter_name}'[/yellow]")
                    else:
                        self.console.print("[red]Usage: filter <name>[/red]")
                        
                elif command.startswith('d ') or command.startswith('details '):
                    parts = command.split(' ', 1)
                    if len(parts) > 1:
                        try:
                            idx = int(parts[1])
                            self.show_device_details(idx)
                        except ValueError:
                            self.console.print("[red]Invalid device index[/red]")
                    else:
                        self.console.print("[red]Usage: details <index>[/red]")
                        
                elif command.startswith('c ') or command.startswith('connect '):
                    parts = command.split(' ', 1)
                    if len(parts) > 1:
                        try:
                            idx = int(parts[1])
                            await self.connect_and_explore(idx)
                        except ValueError:
                            self.console.print("[red]Invalid device index[/red]")
                    else:
                        self.console.print("[red]Usage: connect <index>[/red]")
                        
                elif command in ['e', 'export']:
                    filename = Prompt.ask("Export filename", default="")
                    self.export_results(filename if filename else None)
                    
                elif command in ['q', 'quit', 'exit']:
                    self.console.print("[bold yellow]Goodbye![/bold yellow]")
                    break
                    
                elif command in ['h', 'help']:
                    self.print_help()
                    
                else:
                    self.console.print("[red]Unknown command. Type 'help' for available commands.[/red]")
                    
            except KeyboardInterrupt:
                self.console.print("\n[yellow]Interrupted[/yellow]")
                break
            except Exception as e:
                self.console.print(f"[red]Error: {e}[/red]")
                logger.exception("Command error")

@click.command()
@click.option('--timeout', '-t', default=30, help='Scan timeout in seconds')
@click.option('--export', '-e', 'export_file', help='Export results to JSON file')
@click.option('--interactive', '-i', is_flag=True, help='Run in interactive mode')
@click.option('--quiet', '-q', is_flag=True, help='Quiet mode (no rich output)')
def main(timeout: int, export_file: Optional[str], interactive: bool, quiet: bool):
    """
    SES-imagotag E300 BLE Scanner
    
    A professional tool for scanning and analyzing BLE devices,
    specifically designed for reverse engineering the SES-imagotag E300.
    """
    if quiet:
        # Disable rich output for quiet mode
        console = Console(quiet=True)
    else:
        console = Console()
        
    try:
        scanner = BLEScanner(scan_timeout=timeout)
        
        if interactive:
            # Run interactive mode
            asyncio.run(scanner.interactive_mode())
        else:
            # Run single scan
            console.print("[bold green]Starting BLE scanner...[/bold green]")
            asyncio.run(scanner.scan())
            
            if export_file:
                scanner.export_results(export_file)
                
    except KeyboardInterrupt:
        console.print("\n[yellow]Scan interrupted by user[/yellow]")
    except Exception as e:
        console.print(f"[red]Error: {e}[/red]")
        logger.exception("Scanner error")
        sys.exit(1)

if __name__ == "__main__":
    main()