$ErrorActionPreference = "Stop"

$force = $false
foreach ($arg in $args) {
    if ($arg -in @("--force", "-f", "-force")) {
        $force = $true
    }
}

$root = if ($PSScriptRoot) { $PSScriptRoot } else { (Get-Location).ProviderPath }
Push-Location -LiteralPath $root
$latexOut = $null
try {
    $cacheDir = Join-Path $root ".build_cache"
    $utf8NoBom = New-Object System.Text.UTF8Encoding($false)
    $latin1 = [System.Text.Encoding]::GetEncoding(28591)

    if ($force -and (Test-Path -LiteralPath $cacheDir)) {
        Remove-Item -LiteralPath $cacheDir -Recurse -Force
    }
    New-Item -ItemType Directory -Path $cacheDir -Force | Out-Null

    $cxx = $env:CXX
    if ([string]::IsNullOrWhiteSpace($cxx)) {
        $candidates = @(
            "g++-16", "g++-15", "g++-14", "g++-13", "g++-12", "g++",
            "C:\msys64\ucrt64\bin\g++.exe",
            "C:\msys64\mingw64\bin\g++.exe"
        )
        foreach ($cand in $candidates) {
            $cmd = Get-Command $cand -ErrorAction SilentlyContinue
            if ($cmd) {
                $cxx = $cmd.Source
                break
            }
        }
        if ([string]::IsNullOrWhiteSpace($cxx)) {
            $cxx = "g++"
        }
    }

    $cxxCacheFile = Join-Path $cacheDir "cxx"
    $cachedCxx = if (Test-Path -LiteralPath $cxxCacheFile) {
        [System.IO.File]::ReadAllText($cxxCacheFile, $utf8NoBom)
    } else {
        $null
    }
    if ($cachedCxx -ne $cxx) {
        Remove-Item -LiteralPath $cacheDir -Recurse -Force
        New-Item -ItemType Directory -Path $cacheDir -Force | Out-Null
        [System.IO.File]::WriteAllText($cxxCacheFile, $cxx, $utf8NoBom)
    }

    function Get-CodeHash {
        param([string]$Compiler, [string]$FilePath)

        $resolved = Get-Command $Compiler -ErrorAction SilentlyContinue
        $psi = New-Object System.Diagnostics.ProcessStartInfo
        $psi.FileName = if ($resolved) { $resolved.Source } else { $Compiler }
        $psi.Arguments = "-E -dD -P -fpreprocessed -x c++ `"$FilePath`""
        $psi.WorkingDirectory = $root
        $psi.UseShellExecute = $false
        $psi.RedirectStandardOutput = $true
        $psi.RedirectStandardError = $true

        $proc = [System.Diagnostics.Process]::Start($psi)
        $stderrTask = $proc.StandardError.ReadToEndAsync()
        $ms = New-Object System.IO.MemoryStream
        $proc.StandardOutput.BaseStream.CopyTo($ms)
        $proc.WaitForExit()
        $stderr = $stderrTask.GetAwaiter().GetResult()

        if ($proc.ExitCode -ne 0) {
            if ($stderr) { [Console]::Error.Write($stderr) }
            exit $proc.ExitCode
        }

        # ISO-8859-1 maps bytes 1:1 so stripping ASCII whitespace matches `tr -d '[:space:]'` byte-for-byte
        $stripped = [regex]::Replace($latin1.GetString($ms.ToArray()), '[ \t\r\n\f\v]+', '')
        $bytes = $latin1.GetBytes($stripped)

        $md5 = [System.Security.Cryptography.MD5]::Create()
        try {
            $hashBytes = $md5.ComputeHash($bytes)
        } finally {
            $md5.Dispose()
        }
        return ([System.BitConverter]::ToString($hashBytes).Replace("-", "").ToLowerInvariant()).Substring(0, 6)
    }

    Write-Host "=== 1. Check sintassi C++ + Hash ($cxx) ==="
    $hashesFile = Join-Path $root "hashes.tex"

    $hashLines = New-Object System.Collections.Generic.List[string]
    $compiled = 0
    $skipped = 0

    $templateHpp = Join-Path $root "code\contest\template.hpp"
    $templateMtime = (Get-Item -LiteralPath $templateHpp).LastWriteTimeUtc

    $cppFiles = @(Get-ChildItem -Path (Join-Path $root "code") -Filter "*.cpp" -Recurse -File |
        ForEach-Object { $_.FullName.Substring($root.Length + 1).Replace('\', '/') })
    [Array]::Sort($cppFiles, [System.StringComparer]::Ordinal)

    foreach ($f in $cppFiles) {
        $cacheFile = Join-Path $cacheDir ($f.Replace('/', '__') + ".cache")
        $fullPath = Join-Path $root ($f.Replace('/', '\'))
        $fileMtime = (Get-Item -LiteralPath $fullPath).LastWriteTimeUtc

        if ($f -like "code/contest/*") {
            if (-not $force -and (Test-Path -LiteralPath $cacheFile) -and ($fileMtime -le (Get-Item -LiteralPath $cacheFile).LastWriteTimeUtc)) {
                $skipped++
                continue
            }
            Write-Host "Compilo $f..."
            & $cxx -std=c++20 -fsyntax-only -Wall -Wextra -Wshadow $f
            if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
            [System.IO.File]::WriteAllText($cacheFile, "OK`n", $utf8NoBom)
            $compiled++
        } else {
            if (-not $force -and (Test-Path -LiteralPath $cacheFile)) {
                $cacheMtime = (Get-Item -LiteralPath $cacheFile).LastWriteTimeUtc
                if ($fileMtime -le $cacheMtime -and $templateMtime -le $cacheMtime) {
                    $h = [System.IO.File]::ReadAllText($cacheFile, $utf8NoBom).Trim()
                    $hashLines.Add("\trdsetHash{$f}{$h}")
                    $skipped++
                    continue
                }
            }
            & $cxx -std=c++20 -fsyntax-only -Wall -Wextra -Wshadow -include code/contest/template.hpp $f
            if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
            $h = Get-CodeHash -Compiler $cxx -FilePath $f
            Write-Host "Compilo $f [$h]..."
            [System.IO.File]::WriteAllText($cacheFile, "$h`n", $utf8NoBom)
            $hashLines.Add("\trdsetHash{$f}{$h}")
            $compiled++
        }
    }

    $newHashes = if ($hashLines.Count -gt 0) { ($hashLines -join "`n") + "`n" } else { "" }
    $oldHashes = if (Test-Path -LiteralPath $hashesFile) { [System.IO.File]::ReadAllText($hashesFile, $utf8NoBom) } else { $null }
    if ($oldHashes -ne $newHashes) {
        $tmpHashes = Join-Path $cacheDir ("hashes." + [System.Guid]::NewGuid().ToString("N").Substring(0, 8) + ".tmp")
        [System.IO.File]::WriteAllText($tmpHashes, $newHashes, $utf8NoBom)
        Move-Item -LiteralPath $tmpHashes -Destination $hashesFile -Force
    }

    Write-Host "C++: $compiled compilati, $skipped invariati (cache)."

    Write-Host "=== 2. Compilazione PDF (3 passaggi per indice e header) ==="
    $latexDirName = "t." + [System.Guid]::NewGuid().ToString("N").Substring(0, 8)
    $latexRelOut = ".build_cache/$latexDirName"
    $latexOut = Join-Path $cacheDir $latexDirName
    New-Item -ItemType Directory -Path $latexOut -Force | Out-Null
    $logPath = Join-Path $latexOut "trd.log"
    $tmpPdf = Join-Path $latexOut "trd.pdf"

    function Invoke-Latex {
        & pdflatex -interaction=nonstopmode -halt-on-error "-output-directory=$latexRelOut" -jobname=trd main.tex | Out-Null
        if ($LASTEXITCODE -ne 0) {
            Write-Host "ERRORE LaTeX:"
            if (Test-Path -LiteralPath $logPath) {
                $errMatches = Select-String -Path $logPath -Pattern '^!' -Context 0,5
                if ($errMatches) {
                    foreach ($m in $errMatches) {
                        Write-Host $m.Line
                        foreach ($post in $m.Context.PostContext) {
                            Write-Host $post
                        }
                    }
                } else {
                    Get-Content -LiteralPath $logPath -Tail 20 | ForEach-Object { Write-Host $_ }
                }
            }
            exit 1
        }
    }
    Invoke-Latex
    Invoke-Latex
    Invoke-Latex

    $pagesInfo = $null
    if (Get-Command pdfinfo -ErrorAction SilentlyContinue) {
        $pagesMatch = & pdfinfo $tmpPdf | Select-String "Pages" | Select-Object -First 1
        if ($pagesMatch) { $pagesInfo = $pagesMatch.Line }
    }
    if (-not $pagesInfo -and (Test-Path -LiteralPath $logPath)) {
        $logText = ([System.IO.File]::ReadAllText($logPath)) -replace '[\r\n]+', ''
        if ($logText -match 'Output written on [^()]*\.pdf \((\d+) pages?') {
            $pagesInfo = "Pages: $($Matches[1])"
        }
    }

    Move-Item -LiteralPath $tmpPdf -Destination (Join-Path $root "main.pdf") -Force

    Write-Host "=== 3. Conteggio pagine ==="
    if ($pagesInfo) {
        Write-Host $pagesInfo
    } else {
        Write-Host "Apri main.pdf per controllare le pagine (max 25)."
    }
} finally {
    if ($latexOut -and (Test-Path -LiteralPath $latexOut)) {
        Remove-Item -LiteralPath $latexOut -Recurse -Force -ErrorAction SilentlyContinue
    }
    Pop-Location
}
