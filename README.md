# BLAF
**BLAF** *(Barely Lightweight Application Framework)* - a cross-platform framework for applications *(for video games)*.

# What is the ESSENCE?
As previously mentioned, this is a *cross-platform* framework for applications with a *modular structure*. Or, to be
more precise, *primarily for **video games***. Framework does not come with an extensive set of built-in tools or a
narrow, specific focus. This versatility allows for the *creation of a wide variety of different projects*.

# WHY was it created?
Following the defense of a similar project in college [(GABR)](https://github.com/RomanBogatyrev2006/GABR), the decision was made to create something comparable. But **better**, more **impressive**, and with **3D**! On early stages, this framework was planned as a full-fledged game engine, with a extensive toolset designed for the efficient creation of 3D games featuring open worlds or expansive
levels. However, while writing the *application module* and *debug module*, it became clear that a project of this scale
was practically unmanageable for a single person with limited programming experience. Consequently, the *project was
repurposed from a game engine into a framework, without extensive toolset and not tailored to any specific video
game genre.* Instead, it offers the *flexibility to create any game, as users can **modify** or **extend** existing systems,
tools, and modules.* Of course, this project may have limited appeal, but **it was never intended to compete with
other frameworks or game engines.** **(This is not competitor of Godot or Unity or Unreal Engine, etc.)**

# What's READY, and what's PLANNED for the future?
**It's ready for now:**
* Support of Windows 10-11 (x64)
* Core module (blafCore):
* * Application class
* * Entry point
* * Launch arguments
* * Timers and FPS limiter
* * Window class
* Debug module (blafDebug):
* * Logger
* * Asserts
* File handling module (blafFile):
* * Working with binary files
* Input module (blafInput):
* * Handling keyboard input
* * Handling mouse input
* * Detecting connected gamepads
* * Gamepad vibrations
* * Checking the gamepad's battery level

**Currently in progress:**
* Core module (blafCore):
* * SIMD support and memory things
* Rendering module (blafRender):
* * Interface for interacting with renderer

**At the moment, it is planned to do:**
* Support of Linux/Unix
* DirectX 11 rendering
* OpenGL (4.4) rendering
* Core module (blafCore):
* * Default data types
* * Support of X11 and Wayland
* File handling module (blafFile):
* * Interaction with .ini files and other non-binary files
* Input module (blafInput):
* * Full controller support
* Rendering module (blafRender):
* * Rendering.

# What are the TECHNICAL SPECIFICATIONS?
* Written in **C++** (C++17).
* **CMake** is used to facilitate building the project for different systems.
* **Windows** 10-11 **(x64)**.

# What you NEED for building?
* C++17 compiler *(At the moment, BLAF can only be compiled using MSVC (and therefore only on Windows)).*
* CMake *(3.20)*.

# Is AI being used here?!
**Short answer: NO**. Long answer: AI is used only occasionally for looking up information. But project's
source code itself is **not written using AI**, it **doesn't contains AI**-generated code snippets, and
contributing to the project using AI os **prohibited!**

# LICENSE?
This project is distributed under **MIT license**.