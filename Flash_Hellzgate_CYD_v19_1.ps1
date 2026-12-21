$Bin32 = Join-Path $PSScriptRoot "Hellzgate_CYD_Display_3p2_ESP32E_ST7789_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin"
$Bin28 = Join-Path $PSScriptRoot "Hellzgate_CYD_Display_ILI9341_2_nodes_1to9_colors_devices_leprechaun_v19_1_merged_0x0.bin"

$Has32 = Test-Path $Bin32
$Has28 = Test-Path $Bin28

if (-not $Has32 -and -not $Has28) {
    Write-Host "Put this script in the same folder as your Hellzgate CYD v19.1 .bin file(s) and run it again." -ForegroundColor Red
    Read-Host "Press Enter to exit"
    exit 1
}

if ($Has32 -and $Has28) {
    Write-Host "Which Hellzgate CYD v19.1 board are you flashing?" -ForegroundColor Cyan
    Write-Host "  [1] 3.2`" ESP32E ST7789"
    Write-Host "  [2] 2.8`" ILI9341_2"
    $Choice = Read-Host "Enter 1 or 2"
    if ($Choice -eq "1") { $BinPath = $Bin32 }
    elseif ($Choice -eq "2") { $BinPath = $Bin28 }
    else {
        Write-Host "Invalid choice." -ForegroundColor Red
        Read-Host "Press Enter to exit"
        exit 1
    }
} elseif ($Has32) {
    $BinPath = $Bin32
} else {
    $BinPath = $Bin28
}

Write-Host "Flashing $BinPath at 0x0 (auto-detecting COM port)..." -ForegroundColor Cyan
py -m esptool --chip esp32 --baud 460800 write-flash 0x0 "$BinPath"

Write-Host ""
Read-Host "Done. Press Enter to close"
