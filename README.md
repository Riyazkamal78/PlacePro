# PlacePro

PlacePro is a placement officer dashboard for campus recruitment. It includes student records, drive eligibility, interview schedules, offers, placement analytics, and CSV export.

## Run the C++ version on Windows

1. Install Visual Studio 2022 or Visual Studio Build Tools 2022. In the installer, select **Desktop development with C++** and include **C++ CMake tools for Windows**.
2. Download and extract the latest repository ZIP. Open **Developer Command Prompt for VS 2022** and change into the extracted project folder containing `CMakeLists.txt` and `dist`.
3. If a Python server is already running on port 8080, stop it with **Ctrl+C**. Run these commands from the project folder. The first build downloads dependencies from GitHub.

```cmd
cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
build\Release\placepro.exe
```

4. Open [http://127.0.0.1:8080](http://127.0.0.1:8080). Go to **Recruitment drives**, click **View** on a drive, and look for **Checked by the C++ backend**. Press **Ctrl+C** in the terminal to stop the server.

### Linux

With CMake 3.24+ and a C++17 compiler installed, run from the project folder:

```sh
cmake -S . -B build
cmake --build build
./build/placepro
```

## How it works

- `dist/index.html`, `dist/style.css`, and `dist/app.js` provide the HTML, CSS, and JavaScript dashboard.
- `backend/main.cpp` serves the dashboard and handles `POST /api/eligibility`. Its `isEligible` function checks the minimum CGPA and matches the student's department unless a drive accepts all departments.
- The dashboard sends student IDs, departments, and CGPAs to the local server. C++ returns the matching IDs. Student names stay in the browser. Records and edits are stored in browser local storage. The placement trend is an illustrative sample.
- The public GitHub Pages demo uses a browser eligibility check. Use the local C++ version to demonstrate the backend.

## Viva demo

Open `backend/main.cpp` and show `isEligible`. Then open the Infosys drive in the local dashboard. With the sample data, it accepts CSE students with a CGPA of at least 7.5. The result panel confirms that C++ performed the check.
