@echo off

set ASSIMP_PATH=%ASSIMP_DIR%
set CMAKE_PATH="cmake"
set ANDROID_NDK_PATH=%NDKRoot%
set ANDROID_CMAKE_PATH=%NDKROOT%/build/cmake

pushd %ASSIMP_PATH%

git checkout master
git pull
::git checkout local_fixes
::git rebase master

@REM rmdir /s /q build_vs
@REM mkdir build_vs
@REM cd build_vs

@REM %CMAKE_PATH% .. ^
@REM   -DCMAKE_SYSTEM_NAME=Windows ^
@REM   -DASSIMP_BUILD_ZLIB=ON ^
@REM   -DBUILD_SHARED_LIBS=OFF ^
@REM   -DASSIMP_BUILD_TESTS=OFF

@REM %CMAKE_PATH% --build . --config RelwithDebInfo

popd

pushd %ASSIMP_PATH%

rmdir /s /q build_android
mkdir build_android
cd build_android

%CMAKE_PATH% .. ^
  -GNinja ^
  -DCMAKE_BUILD_TYPE=Release ^
  -DCMAKE_TOOLCHAIN_FILE=%ANDROID_CMAKE_PATH%/android.toolchain.cmake ^
  -DANDROID_TOOLCHAIN_NAME=aarch64-linux-android-clang ^
  -DCMAKE_SYSTEM_NAME=Android ^
  -DANDROID_NDK=%ANDROID_NDK_PATH% ^
  -DANDROID_NATIVE_API_LEVEL=latest ^
  -DANDROID_TOOLCHAIN=clang ^
  -DASSIMP_ANDROID_JNIIOSYSTEM=OFF ^
  -DANDROID_FORCE_ARM_BUILD=TRUE ^
  -DCMAKE_ANDROID_ARCH_ABI=arm64-v8a ^
  -DANDROID_PLATFORM=android-29 ^
  -DASSIMP_BUILD_ZLIB=ON ^
  -DBUILD_SHARED_LIBS=OFF ^
  -DANDROID_STL=c++_shared ^
  -DASSIMP_BUILD_TESTS=OFF ^
  -DCMAKE_BUILD_TYPE=Release

%CMAKE_PATH% --build .

popd

xcopy %ASSIMP_PATH%\include .\include /e /Y
xcopy %ASSIMP_PATH%\build_vs\include .\include /e /Y

xcopy %ASSIMP_PATH%\build_vs\lib\RelWithDebInfo\assimp.lib .\lib\win64\ /Y
xcopy %ASSIMP_PATH%\build_vs\lib\RelWithDebInfo\assimp-vc142-mt.lib .\lib\win64\ /Y
xcopy %ASSIMP_PATH%\build_vs\lib\RelWithDebInfo\IrrXML.lib          .\lib\win64\ /Y
xcopy %ASSIMP_PATH%\build_vs\lib\RelWithDebInfo\zlibstatic.lib      .\lib\win64\ /Y

xcopy %ASSIMP_PATH%\build_android\lib\libassimp.a                .\lib\android\ /Y
xcopy %ASSIMP_PATH%\build_android\lib\libandroid_jniiosystem.a   .\lib\android\ /Y
xcopy %ASSIMP_PATH%\build_android\lib\libzlibstatic.a            .\lib\android\ /Y
xcopy %ASSIMP_PATH%\build_android\lib\libIrrXML.a                .\lib\android\ /Y

PAUSE

:: flag to disable exceptions:
:: -DCMAKE_CXX_FLAGS=-fno-exceptions