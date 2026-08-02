# Modern C++ Inventory Management System (Dear ImGui UI)

A graphical desktop utility built in modern C++ that manages a product database, filters records in real-time, and preserves structural tables directly to a physical storage disk. This project serves as a foundational benchmark migrating legacy CLI design paradigms to decoupled visual render layouts.

## 🛠️ Tech Stack & Key Paradigms
- **Language Standard:** C++17
- **UI Render Engine:** [Dear ImGui](https://github.com) (Docking Branch via Manifests)
- **Graphics Pipeline Backend:** Microsoft DirectX 11 & Win32 API
- **Dependency Automation:** Microsoft `vcpkg` (Manifest Mode Integration)

## 📋 Features & Architecture
- **Object Encapsulation:** Strict tracking boundaries isolating data mutation routines (`Item`) from vector arrays (`Inventory`).
- **Memory Optimization:** Pervasive pass-by-reference mechanics (`const Type&`) eliminating redundant runtime data copies.
- **State Preservation:** Input/Output file parsing loops backing up data dynamically on runtime teardowns.

## 🚀 Installation & Compilation Setup

### Prerequisites
- Windows 10 / 11 OS
- **Visual Studio** (Community, Professional, or Enterprise)
- The **Desktop Development with C++** workload installed inside the Visual Studio Installer.

### Build and Run Instructions
This project utilizes native Microsoft `vcpkg` manifest automation. You do not need to manually clone or link libraries:

1. Clone this repository onto your local workspace using GitHub Desktop.
2. In Visual Studio, select **File > Open > Project/Solution** and choose your `.sln` or `.vcxproj` project file.
3. Ensure your active build environment dropdown configuration is set to **Debug/Release** and targets **x64**.
4. Press **Ctrl + F5** (or click *Start Without Debugging*). Visual Studio will automatically detect the `vcpkg.json` file, download the official ImGui source code targets, compile dependencies locally, and launch the graphical dashboard application window instantly.
