<p align="center"><img src="screenshots/logo.png" alt="FramePack 2026 logo" width="96"></p>
<h1 align="center">FramePack 2026</h1>
<p align="center">Next-frame video diffusion that packs frame context to a constant length, so a 13B model makes a 60-second 30fps clip on 6 GB of VRAM</p>
<p align="center"><b>FramePack 2026 F1 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-F1-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cv/download_framepack-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

FramePack is the official desktop code and reference implementation from Lvmin Zhang (lllyasviel) for the paper Frame Context Packing and Drift Prevention in Next-Frame-Prediction Video Diffusion Models, listed in the README as a NeurIPS 2025 paper and on arXiv as 2504.12626. The repository at github.com/lllyasviel/FramePack was created on 12 April 2025 and on 30 December 2026 showed 17,625 stars, 1,809 forks, 504 open issues, no archive flag and a last push on 16 October 2025. The LICENSE file is Apache License 2.0. On Hugging Face the original checkpoint lllyasviel/FramePackI2V_HY lists 424,363 downloads and 138 likes, while the F1 checkpoint lllyasviel/FramePack_F1_I2V_HY_20250503 lists 110,436 downloads and 50 likes.

The method packs the input frame context into a constant length so the workload stops growing with video length. The README quotes 2.5 seconds per frame on an RTX 4090 without optimisation and 1.5 seconds per frame with TeaCache, and says 3070 Ti and 3060 class laptops run four to eight times slower. A 60 second clip at 30 fps (1800 frames) from the 13B model fits in 6 GB of GPU memory, which is the detail that made the project popular: frames appear progressively during generation instead of arriving at the end, so you see the result taking shape section by section.

Windows users get a one-click package from the releases tab, framepack_cu126_torch26.7z, 1.81 GB, built on CUDA 12.6 and PyTorch 2.6, with update.bat to refresh and run.bat to start. Models download from Hugging Face on first launch and the README puts that at more than 30 GB. The interface is Gradio and ships as demo_gradio.py, and a second script demo_gradio_f1.py runs the FramePack-F1 model dated 3 May 2025. Below are the requirements, the GUI controls, the TeaCache and quantization tradeoffs, install steps for Windows and Linux, and an FAQ.

## Screenshots

![FramePack Gradio interface with an image slot, prompt box, Quick List of example prompts, Start and End Generation buttons, TeaCache checkbox, seed 31337, Total Video Length 5 seconds, Steps 100 and Distilled CFG Scale](screenshots/framepack-2026-1.jpg)

![FramePack interface configured for a one-minute clip with Total Video Length set to 60 seconds and the prompt about a girl dancing gracefully](screenshots/framepack-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cv/download_framepack-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **Constant-length frame context packing:** The context window keeps a fixed size no matter how long the clip runs, so a 13B video model works the same at 5 seconds and at 60 seconds. The README describes it as next-frame-section prediction, where the model generates a section, keeps the latents that matter, and moves on.
- **60 seconds on 6 GB of VRAM:** The README states the 13B model produces 1800 frames at 30 fps from 6 GB of GPU memory and explicitly confirms laptop GPUs are covered. Reported speed is 2.5 seconds per frame on an RTX 4090, or 1.5 seconds per frame with TeaCache, with 3070 Ti and 3060 laptops four to eight times slower.
- **Progressive output and latent preview:** Because the model predicts forward frame by frame, the result grows on screen while it renders. The Gradio interface shows a per-section progress bar and a Next Latents preview of the coming section, and the finished clip sits in a Finished Frames player set to autoplay and loop.
- **FramePack-F1 model:** demo_gradio_f1.py loads lllyasviel/FramePack_F1_I2V_HY_20250503, the F1 checkpoint published in May 2025 and announced in the repository discussions. It runs behind its own window titled FramePack-F1 with the same controls as the main interface.
- **TeaCache toggle with a documented cost:** Use TeaCache is a checkbox in the GUI, on by default, labelled as faster speed with hands and fingers often slightly worse. The README's own comparison walks through a 5 second test with TeaCache off and on, shows that roughly 30 percent of users get a visibly worse result, and recommends TeaCache for testing ideas and a full diffusion pass for final output. The same advice covers sage-attention, bnb quant and gguf.
- **One-click Windows package:** The release tag windows holds framepack_cu126_torch26.7z at 1.81 GB with CUDA 12.6 and PyTorch 2.6 bundled. Unpack it, run update.bat once to pull the latest code, then run.bat. The README stresses that skipping update.bat leaves you on an older build with unfixed bugs.
- **Gradio interface with tuned presets:** Left side takes the image and prompt with a Quick List of example prompts, right side shows the output and previews. Controls include Total Video Length from 1 to 120 seconds in 0.1 steps, Steps, Distilled CFG Scale defaulting to 10, Seed defaulting to 31337, GPU Inference Preserved Memory from 6 to 128 GB, MP4 Compression and the TeaCache checkbox. The interface itself marks Steps and Distilled CFG Scale as values you should not change.
- **OOM and black output remedies:** Two sliders in the GUI exist for broken runs. Raise GPU Inference Preserved Memory above the 6 GB floor if the model runs out of memory, accepting slower speed, and set MP4 Compression to 16 if the saved video comes out black, since 0 means uncompressed and lower is better quality.
- **Sanity check and prompting guide:** The README ships a fixed image and prompt with all default parameters plus expected outputs for 5 second and 1 minute runs, so a new install can be compared against a known good result before trusting its own footage. A prompting section adds a ChatGPT template that turns an image into a short motion-focused prompt, with the note that larger motion such as dancing holds up better than subtle motion.
- **Speed settings beside the correct ones:** Steps and Distilled CFG Scale carry the warning that changing them is not recommended, while the hidden sliders (Latent Window Size, CFG Scale, CFG Re-Scale, Negative Prompt) are switched off in the interface. The README also mentions a visible note that ending actions render before starting actions because of inverted sampling, so a clip that seems to open late is expected to catch up.

## What's new in F1

- **Constant-length frame context packing**
- **60 seconds on 6 GB of VRAM**
- **Progressive output and latent preview**
- **FramePack-F1 model**

## How to install

1. On Windows download framepack_cu126_torch26.7z (1.81 GB) from the releases tab of the repository. Unpack it with 7-Zip, then run update.bat once to pull the current code.
2. Start the app with run.bat. The first launch downloads more than 30 GB of model weights from Hugging Face, so keep the machine on a steady connection until the load finishes.
3. Drop an image into the Image box on the left, then write a short motion prompt such as The girl dances gracefully, with clear movements, full of charm. The Quick List below the prompt box fills in example prompts if you want a starting point.
4. Set Total Video Length in seconds. The slider runs from 1 to 120 in 0.1 steps; the README's worked examples use 5 seconds first and 60 seconds later.
5. Leave Steps and Distilled CFG Scale at their defaults and keep Seed at 31337 if you want a repeatable run. Turn Use TeaCache off for the highest quality and on for faster experiments.
6. Press Start Generation. The progress bar moves section by section, the Next Latents preview shows the upcoming frames, and the clip plays in Finished Frames while it grows. End Generation stops the run early.
7. If the run dies with an out of memory error, raise GPU Inference Preserved Memory above 6 GB and restart. If the mp4 comes out black, set MP4 Compression to 16.
8. For FramePack-F1, run python demo_gradio_f1.py instead of demo_gradio.py on Linux, or the F1 entry point inside the Windows package. The F1 model is a separate checkpoint, lllyasviel/FramePack_F1_I2V_HY_20250503, not a flag on the main model.
9. On Linux install Python 3.10, then pip install torch torchvision torchaudio --index-url https://download.pytorch.org/whl/cu126, pip install -r requirements.txt, and python demo_gradio.py. The script accepts --share, --port and --server.
10. Optional: pip install sageattention==1.0.6 for the sage-attention kernel. The README suggests a first run without it, and without TeaCache, because both can shift the output.
11. Use the sanity check before your own footage. Download the reference image from the README, run the fixed prompt with TeaCache off and default values, and compare the 5 second and 60 second outputs against the clips the repository publishes.
12. To write prompts consistently, feed the model the ChatGPT instruction from the README: describe subject, then motion, then scene, prefer large motion like dancing or jumping over small motion, and return one prompt per image.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows or Linux. Windows is served by the one-click 7z package in the releases tab (tag windows, framepack_cu126_torch26.7z, 1.81 GB); Linux installs from pip with an independent Python 3.10 | Windows 11 x64 with the one-click package, or Linux with Python 3.10 |
| Graphics Card | NVIDIA GPU from the RTX 30XX, 40XX or 50XX series that supports fp16 and bf16. The README states GTX 10XX and 20XX are not tested | RTX 30XX and newer |
| GPU memory | At least 6 GB. The 6 GB figure covers a 60 second video at 30 fps (1800 frames) with the 13B model, and the README notes laptop GPUs are fine | 8 GB or more so the GPU Inference Preserved Memory slider can be raised above the 6 GB floor |
| Disk and models | The README warns that model weights are downloaded automatically and exceed 30 GB from Hugging Face. The one-click package adds 1.81 GB on top | At least 60 GB free before the first generation |
| CUDA and PyTorch | The Windows package pins CUDA 12.6 and PyTorch 2.6. The Linux instructions install torch, torchvision and torchaudio from the cu126 wheel index, then pip install -r requirements.txt | The bundled CUDA 12.6 build, or the cu126 wheel index on Linux |
| Python dependencies | requirements.txt pins accelerate 1.6.0, diffusers 0.33.1, transformers 4.46.2, gradio 5.23.0, sentencepiece 0.2.0, pillow 11.1.0, av 12.1.0, numpy 1.26.2, scipy 1.12.0, requests 2.31.0 and torchsde 0.2.6, plus einops, opencv-contrib-python and safetensors | A dedicated Python 3.10 environment on Linux; on Windows the package already carries the environment |
| Attention backend | PyTorch attention is the default. xformers, flash-attn and sage-attention are supported, and the README pins sageattention 1.0.6 for the optional install while recommending a first run without it because it influences results | The default PyTorch attention path for the sanity check |
| Input | Image-to-video: one uploaded image plus a short motion prompt. The README sanity check uses a download image with the prompt about a man dancing energetically | A clear subject image and a concise motion prompt |

## Compatibility

- Windows 10 and Windows 11 64-bit through the one-click package (framepack_cu126_torch26.7z, CUDA 12.6, PyTorch 2.6)
- Linux with an independent Python 3.10; torch, torchvision and torchaudio from the cu126 index, then pip install -r requirements.txt
- NVIDIA RTX 30XX, 40XX and 50XX with fp16 and bf16 support; GTX 10XX and 20XX are untested per the README
- Minimum 6 GB GPU memory for a 60 second, 30 fps, 1800 frame clip with the 13B model
- Models: lllyasviel/FramePackI2V_HY (424,363 downloads, 138 likes) and lllyasviel/FramePack_F1_I2V_HY_20250503 (110,436 downloads, 50 likes) on Hugging Face
- Pinned dependencies: accelerate 1.6.0, diffusers 0.33.1, transformers 4.46.2, gradio 5.23.0, sentencepiece 0.2.0, pillow 11.1.0, av 12.1.0, numpy 1.26.2, scipy 1.12.0, requests 2.31.0, torchsde 0.2.6, einops, opencv-contrib-python, safetensors
- Attention backends: PyTorch attention by default, xformers, flash-attn and sageattention 1.0.6 optional
- Interface scripts: demo_gradio.py and demo_gradio_f1.py; both expose --share, --port and --server
- Release history: single release tag windows, 18 April 2025, one asset framepack_cu126_torch26.7z at 1,811,224,139 bytes
- Repository state on 30 December 2026: 17,625 stars, 1,809 forks, 504 open issues, created 12 April 2025, last push 16 October 2025, not archived
- License: Apache License 2.0 (LICENSE in the repository); paper arXiv 2504.12626, NeurIPS 2025 citation given in the README
- Source language: announcements and comments are in English; the README redirects users away from lookalike domains listed in its notice

## FAQ

<details>
<summary>Is FramePack free and under what license?</summary>

Yes. The repository ships the Apache License 2.0 and the weights on Hugging Face are published by the author under the same project terms. There is no paid tier and no account. The README adds a prominent notice that this GitHub repository is the only official FramePack site, and lists lookalike domains such as framepack.co, framepack.net, framepack.ai and framepack.cc as fake, with a warning not to pay money or download files from them.

</details>

<details>
<summary>Which GPU do I need?</summary>

An NVIDIA card from the RTX 30XX, 40XX or 50XX series with fp16 and bf16 support. The README says GTX 10XX and 20XX were not tested. At least 6 GB of GPU memory is required, and the README states laptop GPUs are fine.

</details>

<details>
<summary>Can it really make a one-minute video on 6 GB?</summary>

That is the claim in the README: a 60 second video at 30 fps, which is 1800 frames, generated by the 13B model with 6 GB of GPU memory. The 1 minute walkthrough in the repository uses an image of a girl, the prompt The girl dances gracefully, with clear movements, full of charm. and Total Video Length set to 60.

</details>

<details>
<summary>How fast is it?</summary>

The author reports 2.5 seconds per frame on an RTX 4090 desktop without optimisation and 1.5 seconds per frame with TeaCache, and 4x to 8x slower on a 3070 Ti laptop or a 3060 laptop. The README links a troubleshooting comment for runs much slower than those figures. The first section is often slower than later ones because the device warms up.

</details>

<details>
<summary>What is the difference between FramePack and FramePack-F1?</summary>

F1 is a separate checkpoint, lllyasviel/FramePack_F1_I2V_HY_20250503, dated 3 May 2025 and announced in the repository discussions. It ships as its own script, demo_gradio_f1.py, with its own window title and the same control set. The main script keeps loading the original FramePackI2V_HY checkpoint. A later line, FramePack-P1, is shown as previews and stress tests on the project page from 26 June and 14 July 2025 rather than as a separate packaged build in the repository.

</details>

<details>
<summary>Should I leave TeaCache on?</summary>

For experiments yes, for final renders no. The README's comparison runs the same image and prompt with TeaCache off and on, shows a visibly worse result for about 30 percent of users, and concludes that TeaCache is not really lossless. The recommendation is to try ideas with TeaCache and render the keeper without it. The same advice extends to sage-attention, bnb quantization and gguf builds.

</details>

<details>
<summary>How do I install it on Windows?</summary>

Download framepack_cu126_torch26.7z from the releases tab, which is 1.81 GB and bundles CUDA 12.6 with PyTorch 2.6. Unpack with 7-Zip, run update.bat to fetch the latest code, then run.bat. Skipping update.bat leaves an older build running. First start downloads more than 30 GB of weights from Hugging Face.

</details>

<details>
<summary>How do I install it on Linux?</summary>

Use Python 3.10, then pip install torch torchvision torchaudio --index-url https://download.pytorch.org/whl/cu126, pip install -r requirements.txt, and python demo_gradio.py. The script accepts --share, --port and --server. If you want sage-attention, add pip install sageattention==1.0.6, but try a run without it first since it influences results.

</details>

<details>
<summary>The video came out black or the run ran out of memory. What now?</summary>

Both have sliders in the interface. Raise GPU Inference Preserved Memory above 6 GB when you hit out of memory, which makes generation slower. Set MP4 Compression to 16 if the saved file is black; the slider runs from 0 to 100, where 0 is uncompressed and lower means better quality.

</details>

<details>
<summary>Why do the ending actions appear before the starting actions?</summary>

The GUI carries a note explaining that inverted sampling generates the end of the clip before the beginning. If the opening move is missing at first, you need to wait and it gets generated later. The clip also lengthens on screen while it renders, because this is next-frame-section prediction and every section becomes visible as it finishes.

</details>

<details>
<summary>How should I write prompts?</summary>

Short and motion-focused. The README's examples are one line each, such as The man dances energetically, leaping mid-air with fluid arm swings and quick footwork. It also includes a ChatGPT template that takes an image and returns a single prompt describing subject, then motion, then scene, with a preference for large motion like dancing or jumping over subtle motion. Prompt length inside the model is a separate limit and the interface fills the Quick List with ready examples.

</details>

<details>
<summary>What about the paper and citation?</summary>

The README cites Frame Context Packing and Drift Prevention in Next-Frame-Prediction Video Diffusion Models by Lvmin Zhang, Shengqu Cai, Muyang Li, Gordon Wetzstein and Maneesh Agrawala, in the proceedings of the 39th NeurIPS, 2025, with arXiv 2504.12626. An earlier arXiv entry covers the same system as Packing Input Frame Contexts in Next-Frame Prediction Models for Video Generation.

</details>

<details>
<summary>Where do the two screenshots on this page come from?</summary>

Both are from the repository README. The first is the Gradio interface screenshot the README places under the GUI heading, showing an image slot, the prompt box, the Quick List, the Start and End Generation buttons, the TeaCache checkbox, seed 31337, Total Video Length at 5 seconds, Steps at 100 and Distilled CFG Scale. The second is the settings screenshot the README uses in its Image-to-1-minute section, the same window with Total Video Length set to 60.

</details>

<details>
<summary>Where can I download FramePack 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the FramePack 2026 F1 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: framepack 2026 free download, framepack 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cv/download_framepack-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 Lvmin Zhang.
