<!-- coderabbit-ai-generated:v1 -->

# svid

A small C++ player for video piped to standard input. It uses libmpv to decode and play video and audio, and opens a window without playback controls.

<!-- coderabbit-ai-generated:v1 -->

<!-- coderabbit-ai-generated-section:v1:e3731a3f04e46d9fbca936a8e87fc625e80227fc6b7946b7aaebfb41f701b3a3 -->

## Build on macOS

The project targets macOS 11 Big Sur and later on Intel and Apple silicon. CMake defaults to a deployment target of 11.0 unless you supply `CMAKE_OSX_DEPLOYMENT_TARGET` or `MACOSX_DEPLOYMENT_TARGET`. macOS compatibility has not yet been tested.

Install CMake, pkg-config and a build of mpv that includes libmpv. With Homebrew on a supported macOS release:

```sh
brew install cmake pkgconf mpv
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

To run on Big Sur, libmpv and all its dependencies must also be built for Big Sur and the Mac's architecture. Packages built on newer macOS releases may require a newer OS even when svid targets 11.0. Set `PKG_CONFIG_PATH` to the directory containing the compatible build's `mpv.pc` if needed. A build for one CPU architecture requires matching libraries; building a universal binary requires universal dependencies. The binary dynamically links libmpv and its dependencies, which must remain available at runtime.

<!-- /coderabbit-ai-generated:v1 -->

<!-- coderabbit-ai-generated:v1 -->

<!-- coderabbit-ai-generated-section:v1:f29001bc9bd88f4ed33659f238cc37fecaf0e20f72fded316a76a9218c1f253d -->

## Use

```sh
cat video.mkv | ./build/svid
# Or send a Matroska stream directly from a producer:
ffmpeg -re -i video.mkv -c copy -f matroska - | ./build/svid
```

<!-- coderabbit-ai-generated:v1 -->

<!-- coderabbit-ai-generated-section:v1:2d709151f31691cf3922b25f1687b5fad03c7bf2ebaf69ede0096a62fb7cac44 -->

Audio plays when present. Press space to pause or resume, `f` to toggle fullscreen, and `q` or close the window to quit. Playback ends when the stream ends. Video formats and codecs depend on the installed libmpv build. Use a streamable container: some MP4 files require seeking or have metadata at the end, so they cannot be played reliably through a pipe. The producer may receive a broken pipe when the window closes.

<!-- /coderabbit-ai-generated:v1 -->

<!-- /coderabbit-ai-generated:v1 -->

Build and playback also work on systems with a supported libmpv video output, which can be useful for development.
