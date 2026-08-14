# dylibmaker

Compile C/C++/Objective-C source files into `.dylib` files for iOS ESign injection.

## How it works

1. Put your `.c`, `.cpp`, `.m`, or `.mm` file in this repo
2. Push to `main` (or manually trigger the workflow)
3. GitHub Actions compiles it on a macOS-14 runner using:
   ```
   clang -dynamiclib -arch arm64 -target arm64-apple-ios14.0 -o tweak.dylib source.c
   ```
4. Download the `.dylib` from Releases

## Using in ESign

1. Download the `.dylib` from GitHub Releases
2. Open ESign → tap your app → **Injection**
3. Select **Inject dylib** → choose the downloaded `.dylib`
4. Re-sign and install

## Source file

Edit `tweak.c` with your hook code. The constructor function runs when the dylib is loaded into the app process.
