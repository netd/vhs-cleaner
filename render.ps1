# Renders every printable part to stl\ and an assembly preview to preview.png
#   powershell -ExecutionPolicy Bypass -File render.ps1            (all parts)
#   powershell -ExecutionPolicy Bypass -File render.ps1 roller     (one part)
param([Parameter(ValueFromRemainingArguments = $true)][string[]]$Parts)

$scad = "C:\Program Files\OpenSCAD\openscad.com"
$src  = Join-Path $PSScriptRoot "tape_cleaner.scad"
$out  = Join-Path $PSScriptRoot "stl"
New-Item -ItemType Directory -Force $out | Out-Null

$all = "fit_test","hub_gauge","hub_driver","roller","roller_seat","door_wedge","flex_clamp","enclosure","enclosure_lid","pad_block","pad_clamp",
       "tension_arm","magnet_cap","as5600_bracket","deck","leg","spacer","pivot_tube"
# for beds under ~210 mm also render: deck_left deck_right splice_bar
if (-not $Parts) { $Parts = $all + "preview" }

foreach ($p in $Parts) {
    if ($p -eq "preview") {
        foreach ($v in @(@("preview.png","0,30,0,55,0,25,520"), @("preview_top.png","0,45,0,0,0,0,480"))) {
            Write-Host "rendering $($v[0])"
            & $scad -o (Join-Path $PSScriptRoot $v[0]) --imgsize=1400,1000 --camera=$($v[1]) `
                --colorscheme=Tomorrow --projection=p -D 'part=\"assembly\"' $src 2>&1 |
                Where-Object { "$_" -match "ERROR|WARNING" }
        }
        continue
    }
    Write-Host "rendering $p.stl"
    & $scad -o (Join-Path $out "$p.stl") -D ('part=\"' + $p + '\"') $src 2>&1 |
        Where-Object { "$_" -match "ERROR|WARNING" }
}
