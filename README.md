# Online Store (Variant 1) — C++17 Domain Model

Standalone C++17 implementation of an e-commerce domain model for Laboratory Work #5.

## Domain Model
- `User`, `Customer`, `Admin` — authentication, roles, balance management.
- `Product` — catalog item, pricing, stock reservation/release.
- `OrderItem` — order line with price snapshot at purchase time.
- `Order` — explicit `customer_` reference, total calculation, status lifecycle (`Created`, `Paid`, `InPickupPoint`, `Completed`, `Cancelled`, `Returned`), refunds.
- `PickupPoint` — order registration and issuance.
- `Store` — thread-safe Meyers Singleton managing users, products, pickup points, and orders.

## Build & Run (Windows, MSVC + Ninja)
```powershell
$vcvars = "D:\vsblya\VC\Auxiliary\Build\vcvars64.bat"
cmd /c "`"$vcvars`" && set" | ForEach-Object {
    if ($_ -match '^([^=]+)=(.*)$') {
        [System.Environment]::SetEnvironmentVariable($matches[1],$matches[2], 'Process')
    }
}

$env:Path = "D:\vsblya\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;D:\vsblya\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja;$env:Path"

cmake -S D:\online_store -B D:\online_store\build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build D:\online_store\build-ninja --config Release
.\build-ninja\online_store.exe
