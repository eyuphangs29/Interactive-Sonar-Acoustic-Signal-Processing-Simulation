# Interactive Sonar & Acoustic Signal Processing Simulation

This project is an interactive 2D Sonar simulation built in C++ using the SFML library. It demonstrates real-time acoustic signal processing, echo reflection simulation, threshold-based target detection, and autonomous entity tracking in a maritime surveillance environment.

## 🛠️ Requirements & Environment
* **IDE:** Visual Studio 2022 (or newer)
* **Graphics Library:** SFML (Simple and Fast Multimedia Library)
* **Architecture:** x64 / x86_64
* **Operating System:** Windows

## 🚀 How to Run the Project (Visual Studio)
1. Double-click the `SonarSim.sln` file located in the root directory to open the solution in Visual Studio.
2. Ensure that your build configuration is set to **Debug** or **Release** and targeted for **x64**.
3. Make sure the dynamic link libraries (`sfml-audio-2.dll`, `openal32.dll`, etc.) and game assets (`submarine.png`, `fish.png`, `rock.png`, `arial.ttf`) remain inside the project folder where the execution takes place.
4. Press **F5** or click **Local Windows Debugger** to compile and run the simulation.

## 🕹️ Controls & Navigation
* **Movement:** Use **W, A, S, D** keys to steer the submarine unit through the environment.
* **Sonar Pulse:** The system automatically emits dynamic acoustic sweeps (Sonar Pings) at 1.5-second intervals.
* **Radar Line:** Rotates continuously at 360 degrees to capture data, target boundaries, and log tracking coordinates in real time.

## 📊 Outputs Generated
* Upon running, the simulation collects echo processing data and creates a real-time CSV database named `sonar_data.csv` to monitor the amplitude thresholds (200 units for baseline noise vs. 500 units for target echo reflections).
