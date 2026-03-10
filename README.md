## Prerequisites
* **Package Manager**: [uv](https://docs.astral.sh/uv/)
* **Library**: [Autodesk FBX SDK 2020.3.4](https://aps.autodesk.com/developer/overview/fbx-sdk)

## Setup

### 1. Install FBX SDK

Download and install [**FBX SDK 2020.3.4**](https://aps.autodesk.com/developer/overview/fbx-sdk) from the official website

### 2. Set Environment Variable

Set `FBXSDK_ROOT` to your FBX SDK installation path like this 

```C:\Program Files\Autodesk\FBX\FBX SDK\2020.3.4```

### 3. Build

Run the following command in the project root:

```bash
uv sync
```