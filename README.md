<p align="center"><img src="screenshots/logo.png" alt="Kokoro FastAPI 2026 logo" width="96"></p>
<h1 align="center">Kokoro FastAPI 2026</h1>
<p align="center">Dockerized FastAPI wrapper for the Kokoro-82M text-to-speech model, exposing an OpenAI-compatible speech API with 54 voices in nine languages, streaming audio, captions and a built-in web player</p>
<p align="center"><b>Kokoro FastAPI 2026 0.11.0 — free download for Windows 10/11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-0.11.0-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_kokoro-fastapi-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Kokoro FastAPI is a Dockerized FastAPI wrapper around the Kokoro-82M text-to-speech model. The repository github.com/remsky/Kokoro-FastAPI had 5,841 stars, 984 forks and 35 watchers on 29 December 2026, was created on 30 December 2024 and was last pushed the same day this page was prepared. The code is Apache-2.0 and the model weights it loads from hexgrad/Kokoro-82M are Apache-2.0 as well. The server listens on port 8880 and speaks the OpenAI audio speech contract, so any client that already talks to OpenAI TTS can be pointed at it by changing the base URL and leaving the key as any placeholder string.

The model is small: 82M parameters, 54 voices across nine languages, American and British English, Japanese, Mandarin Chinese, Spanish, French, Hindi, Italian and Brazilian Portuguese. Version 0.11.0, released on 24 December 2026, added Brazilian Portuguese text normalization, a SPEED_MODE=stretch option that changes tempo without shifting pitch, and NORMALIZE_AUDIO to level quiet voices against loud ones. Earlier releases added the OpenAI Realtime websocket route, ElevenLabs and Cartesia compatible websockets for voice agent frameworks, API_KEYS, the web player and per-word caption timestamps. The project bakes prebuilt images for CPU, NVIDIA CUDA (cu126 and cu128), Jetson arm64 and experimental AMD ROCm.

On Windows the normal path is Docker Desktop with the WSL2 backend: docker run -p 8880:8880 ghcr.io/remsky/kokoro-fastapi-cpu:latest, or the gpu tag with --gpus all. Prebuilt images carry the model weights, and the download script verifies a hardcoded sha256 before use. There is also a native route through uv with start-cpu.ps1 and start-gpu.ps1, which needs Python 3.10 or newer and espeak-ng on the system. The maintainers run their benchmarks on Windows 11 Home with WSL2, an RTX 4060 Ti 16GB and an i7-11700, and report 35x to 100x realtime on GPU.

## Screenshots

![FastKoko web player at localhost:8880/web with a Voices panel, cast bar and voice tags, a chapter of The Time Machine in the text editor, and a playback bar at 11:20 of 12:37](screenshots/kokoro-fastapi-2026-2.jpg)

![Swagger page for the Kokoro TTS API listing OpenAI compatible routes such as Create Speech, Download Audio File, List Models and List Voices, plus Phonemize Text and Generate From Phonemes](screenshots/kokoro-fastapi-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_kokoro-fastapi-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **OpenAI-compatible endpoints:** POST /v1/audio/speech, GET /v1/audio/voices, POST /v1/audio/voices/combine, GET /v1/models and GET /v1/models/{model} are exposed under port 8880. The OpenAI Python client works after you set base_url to http://localhost:8880/v1 with any api_key string. Output formats are mp3, wav, opus, flac, aac and pcm.
- **54 voices in nine languages:** Kokoro-82M ships 20 American English voices, 8 British, 5 Japanese, 8 Mandarin Chinese, 3 Spanish, 1 French, 4 Hindi, 2 Italian and 3 Brazilian Portuguese. Voices combine with weights in the name itself, af_bella(2)+af_sky(1) is a two to one mix, and /v1/audio/voices/combine saves the blend as a voicepack file.
- **Web player with read-along:** http://localhost:8880/web serves the FastKoko player. It lists the voices with search and an A to Z toggle, lets you build a cast, inserts voice tags into long text, plays chapters read-along while seeking, and shows character count. The cast exports as JSON voice_aliases that can be sent straight to the API.
- **Streaming and first-token latency:** The speech endpoint streams PCM or MP3 chunks, and chunk sizing is tunable through TARGET_MIN_TOKENS, TARGET_MAX_TOKENS and ABSOLUTE_MAX_TOKENS at 175, 250 and 450 by default. The project measures about 300 ms to first token on GPU with 400-character chunks, under a second on an M3 Pro, and about 3.5 seconds on an older i7.
- **Websockets for voice agents:** OpenAI Realtime on /v1/realtime, ElevenLabs multi-stream on /v1/audio/speech and Cartesia on /tts/websocket accept streamed text and return PCM or MP3 with word timestamps. LiveKit Agents and Pipecat plugins point at the server with base_url, and ENABLE_WEBSOCKET_TTS=false switches the routes off.
- **Captions and word timestamps:** Per-word timestamp generation is available on a captioned speech route, and chunk-level timestamps come with timings for roughly 10 to 20 seconds of audio. Pause tokens show up as empty text entries, and times are seconds in the finished file, so speed and pauses are already accounted for.
- **Text control tokens and SSML:** Inline tags switch speakers with [voice:name], insert gaps with [pause:Ns] and set phonemes with IPA in slashes. SSML input is experimental: send ssml and allow_voice_tags, and voice, prosody rate, break and phoneme elements are translated; malformed SSML is rejected with a 400 and nested DTDs are refused.
- **Phoneme routes:** POST /dev/phonemize returns phonemes and tokens for a string, and POST /dev/generate_from_phonemes synthesizes audio from phonemes you supply. Useful for fixing names and loanwords, and for inspecting what the front end hands the model.
- **Voice tuning, not cloning:** POST /dev/tune takes a 3 to 30 second clip of one English speaker and returns speech nudged toward that voice through inno-kokoro. It is a tuner, off by default behind ENABLE_INNO_TUNER=true, and the docs say to expect a similar voice rather than a match and to tune only voices you have permission to use.
- **What 0.11.0 changed:** SPEED_MODE=stretch generates at normal pace and then stretches tempo without changing pitch, pausing with it. NORMALIZE_AUDIO brings quiet voices closer to loud ones and limits peaks, off by default. Brazilian Portuguese normalization covers numbers, ordinals, currencies, dates, times and units. SSML prosody rates of plus or minus 20 percent now apply as relative changes, and non-streamed WAV files carry real header lengths instead of 4 GB.
- **Security and model provenance:** Images download the weights at a pinned commit and check a hardcoded sha256, falling back to a mirror and then refusing to start if verification fails. The project notes a November 2026 demonstration where researchers took over the hexgrad HuggingFace account and swapped the weights; running images were unaffected because of that hash check.

## What's new in 0.11.0

- **OpenAI-compatible endpoints**
- **54 voices in nine languages**
- **Web player with read-along**
- **Streaming and first-token latency**

## How to install

1. Install Docker Desktop and enable the WSL2 backend on Windows 10 or 11. Confirm the engine answers with docker version, and make sure port 8880 is free.
2. Start the CPU image: docker run -p 8880:8880 ghcr.io/remsky/kokoro-fastapi-cpu:latest. For NVIDIA add --gpus all and use ghcr.io/remsky/kokoro-fastapi-gpu:latest, or the latest-cu128 tag on RTX 50 series cards. AMD takes the rocm image with the /dev/kfd and /dev/dri devices.
3. Or clone github.com/remsky/Kokoro-FastAPI, pick docker/gpu, docker/cpu or docker/rocm, run docker compose up --build from that folder and then return to the repository root.
4. Open http://localhost:8880/docs for the Swagger page, http://localhost:8880/web for the player and http://localhost:8880/health for a liveness check.
5. Call it with the OpenAI client: set base_url to http://localhost:8880/v1 and api_key to any placeholder, then audio.speech.create with model kokoro, a voice such as af_sky+af_bella and an input string.
6. Pick a format with response_format, one of mp3, wav, opus, flac, aac or pcm. Add stream true for chunked playback and stream_to_file to write while it generates.
7. For native run without Docker install astral-uv and espeak-ng, copy the repository and start .\start-cpu.ps1 or .\start-gpu.ps1 from PowerShell. Weights are fetched by docker/scripts/download_model.py if the start script has not done it.
8. To gate the API, set API_KEYS to a JSON list of keys and send them back as Authorization Bearer, xi-api-key or X-API-Key depending on the client. Check /health and the player files stay public; put a TLS reverse proxy in front if the server faces the internet.
9. Change behaviour with environment variables such as SPEED_MODE, NORMALIZE_AUDIO, ENABLE_WEBSOCKET_TTS or ENABLE_INNO_TUNER. The configuration guide in docs/configuration.md covers the image versus build choice and volume mounts.
10. Stop with docker stop on the container, docker compose down in the compose folder, or ./stop-gpu.sh and ./stop-cpu.sh when running natively through uv.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or 11 x64. Docker Desktop with the WSL2 backend is required for the container path. The uv path runs natively in PowerShell | Windows 11 with Docker Desktop and WSL2, or the uv scripts for a native install |
| Docker | Docker Engine or Docker Desktop with Compose for the image and compose paths. The GPU image is CUDA-only and will not run on Apple Silicon or on AMD cards without the ROCm build | Docker Desktop on Windows 11 with WSL2, port 8880 free |
| Python | Python 3.10 or newer for the uv path and for the model download script. The container bundles its own interpreter | Python 3.11 or 3.12 with astral-uv |
| GPU (optional) | NVIDIA GTX 900 series through RTX 40 ships cu126, RTX 50 series and Blackwell ships cu128, Jetson and GH200 arm64 ships cu129. AMD needs the experimental ROCm image on x86_64 | Any NVIDIA card with a recent driver, passed with --gpus all |
| espeak-ng | Needed on native installs as a fallback for unknown words and sounds. The container installs it already | Install espeak-ng before first run so G2P fallbacks work |
| Memory and disk | CPU image holds the model in RAM and the project measured roughly 1.3 to 1.5 GB resident after requests in 0.10.0. Docker images and model weights take a few gigabytes on disk | 8 GB RAM for CPU use, 16 GB or more with a GPU, SSD for images |
| Network | The image download needs access to ghcr.io. First start downloads or unpacks model weights and checks them against the pinned hash | A connection that can reach ghcr.io and huggingface.co once |

## Compatibility

- Windows 10 and 11 x64 through Docker Desktop with WSL2, or natively through uv with Python 3.10 or newer and espeak-ng installed
- Prebuilt container images for linux/amd64 and linux/arm64 on CPU and NVIDIA CUDA, plus experimental ROCm on linux/amd64
- Apple Silicon runs the CPU image under Docker, or the native MPS path through ./start-gpu_mac.sh with uv
- OpenAI audio speech client library version 1.x and 2.x. The Realtime websocket needs websocket_base_url set to ws://localhost:8880/v1 because SDK 2.x forces wss on its own
- ElevenLabs multi-stream and Cartesia websocket plugins from LiveKit Agents and Pipecat connect with base_url, api_key placeholder and a Kokoro voice name as the voice id
- Model: hexgrad/Kokoro-82M at a pinned commit, Apache-2.0 weights, 54 voices, nine languages, English plus dict-based G2P for the rest and espeak-ng as fallback
- Output: mp3, wav, opus, flac, aac and raw PCM; websockets limit PCM to 8 to 48 kHz and the Realtime route to 24 kHz
- Integrations documented in the repository: SillyTavern, Open WebUI, Home Assistant through wyoming_openai, GPUStack, Unraid, Umbrel and several audiobook readers

## FAQ

<details>
<summary>Is Kokoro FastAPI free?</summary>

Yes. The wrapper code is Apache-2.0 and the Kokoro-82M weights are Apache-2.0. There is no account and no key needed locally; api_key is a placeholder unless you enable API_KEYS. You only pay for the hardware you run it on.

</details>

<details>
<summary>Does it work on Windows?</summary>

Yes, two ways. The usual one is Docker Desktop with the WSL2 backend, either docker run with a prebuilt image or docker compose from the docker/cpu or docker/gpu folder. The other is native through uv with start-cpu.ps1 or start-gpu.ps1, which needs Python 3.10 or newer and espeak-ng. The maintainers benchmark on Windows 11 Home with WSL2.

</details>

<details>
<summary>Which GPU do I need?</summary>

None. The CPU image runs on a laptop and the project quotes roughly 3.5 seconds to first token on an older i7, under a second on an M3 Pro. On NVIDIA, GTX 900 through RTX 40 uses the cu126 tag, RTX 50 series uses latest-cu128, Jetson and GH200 use the arm64 build, and AMD takes the experimental ROCm image.

</details>

<details>
<summary>How many voices and languages are there?</summary>

Kokoro-82M ships 54 voices: 20 American English, 8 British, 5 Japanese, 8 Mandarin Chinese, 3 Spanish, 1 French, 4 Hindi, 2 Italian and 3 Brazilian Portuguese. Non-English support depends on how much training data each voice had, and the model authors warn French and short utterances are the weakest cases.

</details>

<details>
<summary>Can I mix voices?</summary>

Yes. Write a weighted combination in the voice field such as af_bella(2)+af_sky(1), and the ratios are normalized for you. POST /v1/audio/voices/combine returns the blend as a voicepack you can save and use by name later. The web player's cast export gives you voice_aliases JSON for longer mixes.

</details>

<details>
<summary>Is this a voice cloner?</summary>

No. /dev/tune takes a short reference clip and nudges an existing English voice toward it through inno-kokoro; the docs call it a tuner, not a cloner, and say to expect a similar voice rather than a match. It is off by default behind ENABLE_INNO_TUNER=true and only works on English voices.

</details>

<details>
<summary>Which formats can it output?</summary>

mp3, wav, opus, flac, aac and raw PCM. Streaming returns chunks, websockets carry PCM from 8 to 48 kHz or MP3 on the ElevenLabs route, and the Realtime route is 24 kHz PCM only. Note that a downloaded format different from response_format is refused with 422 when return_download_link is set.

</details>

<details>
<summary>How do I lock the API down?</summary>

Set API_KEYS to a JSON list of keys and clients must send one as Authorization Bearer, xi-api-key or X-API-Key. /health and the player files stay open. The project calls this a convenience feature and recommends a TLS reverse proxy in front if the server is public.

</details>

<details>
<summary>What changed in 0.11.0?</summary>

SPEED_MODE=stretch slows or speeds speech after generation without changing pitch, NORMALIZE_AUDIO levels quiet voices, Brazilian Portuguese normalization was added, SSML prosody rates now act as relative changes, and non-streamed WAV headers report the real length instead of 4 GB. GAP_TRIM_MS=0 now disables trimming instead of muting every chunk.

</details>

<details>
<summary>Where did the screenshots come from?</summary>

Both are assets from the remsky/Kokoro-FastAPI repository. webui-screenshot.png shows the FastKoko player at /web with the Voices panel, the cast bar, a chapter of The Time Machine loaded in the editor, and a playback bar reporting 11:20 of 12:37. docs-screenshot.png shows the Swagger page at /docs listing the OpenAI compatible speech, model, voices and combine routes plus the phonemize routes.

</details>

<details>
<summary>What can it not do?</summary>

It is a speech server, not a chat app, and it has no speech recognition. The Realtime route accepts text only and ignores instructions. Voice tuning is a nudge toward a reference clip, not cloning. The Realtime websocket is 24 kHz PCM. The GPU image is CUDA only, so Apple Silicon needs the CPU image or the native uv path. And with a very long input the model chunks text, so prosody can drift at chunk boundaries.

</details>

<details>
<summary>Where can I download Kokoro FastAPI 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Kokoro FastAPI 2026 0.11.0 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: kokoro fastapi 2026 free download, kokoro fastapi 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_kokoro-fastapi-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 remsky.
