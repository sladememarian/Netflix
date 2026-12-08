param(
	[switch]$RunTests
)

$ErrorActionPreference = "Stop"

New-Item -ItemType Directory -Force -Path "build" | Out-Null

$common = @(
	"main/TextUtils.cpp",
	"main/CatalogAVL.cpp",
	"main/WatchHistory.cpp",
	"main/TopKHeap.cpp",
	"main/MergeSort.cpp",
	"main/OrderStatAVL.cpp",
	"main/NetflixSystem.cpp",
	"main/ConsoleUI.cpp"
)

Write-Host "Building main program..."
g++ -std=c++11 -Wall -Wextra -I main main/main.cpp $common -o build/mini_netflix.exe
if($LASTEXITCODE -ne 0) {
	exit $LASTEXITCODE
}

$tests = @(
	"test_catalog",
	"test_history",
	"test_topk_sort",
	"test_bonus",
	"test_system"
)

foreach($testName in $tests) {
	Write-Host "Building $testName..."
	g++ -std=c++11 -Wall -Wextra -I main $common "tests/$testName.cpp" -o "build/$testName.exe"
	if($LASTEXITCODE -ne 0) {
		exit $LASTEXITCODE
	}
}

if($RunTests) {
	foreach($testName in $tests) {
		Write-Host "Running $testName..."
		& "build/$testName.exe"
		if($LASTEXITCODE -ne 0) {
			exit $LASTEXITCODE
		}
	}
	Write-Host "All tests passed."
} else {
	Write-Host "Build finished. Run .\build.ps1 -RunTests to run the tests."
}
