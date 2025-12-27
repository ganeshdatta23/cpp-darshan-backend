# Darshan Backend (C++)

A robust C++ implementation of the Darshan backend service, replicating the functionality of the Python FastAPI version.

## Features

- **Authentication**: JWT-based auth, Registration, Login.
- **Spiritual Activities**: Log Japa, Pranayama, and daily Darshan (limited to 1 per day).
- **Statistics**: Aggregated daily and total stats.
- **Locations**: Manage saved locations (Admin).
- **Events**: Bulk create and list events.
- **Compass**: Calculate bearing/distance logic.

## Technology Stack

- **Language**: C++17
- **Server**: [cpp-httplib](https://github.com/yhirose/cpp-httplib)
- **Database**: PostgreSQL (libpq)
- **JSON**: [nlohmann/json](https://github.com/nlohmann/json)
- **Dependency Management**: [vcpkg](https://github.com/microsoft/vcpkg)

## Prerequisites

- **CMake** (3.16+)
- **Visual Studio** (Windows) or **GCC/Clang** (Linux)
- **vcpkg** installed in the project root or accessible.
- **PostgreSQL** database running.

## Setup

1.  **Clone vcpkg** (if not already done):
    ```bash
    git clone https://github.com/microsoft/vcpkg.git
    ./vcpkg/bootstrap-vcpkg.bat # Windows
    ./vcpkg/bootstrap-vcpkg.sh  # Linux
    ```

2.  **Configuration**:
    Create a `.env` file in the root directory:
    ```env
    POSTGRES_URL_NON_POOLING=postgresql://postgres:password@localhost:5432/darshan_db
    SECRET_KEY=your_secret_key
    ```

## Build

### Windows
Run the provided build script:
```cmd
build.bat
```

### Linux
```bash
./vcpkg/vcpkg install
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake 
cmake --build .
```

## Running

```cmd
cd build/Release
darshan_backend.exe
```
The server starts on port `8000`.

## API Endpoints

-   `POST /sgvd/auth/register`
-   `POST /sgvd/auth/login`
-   `POST /sgvd/spiritual/darshan`
-   `GET /sgvd/spiritual/stats`
-   ... (and others matching Python API)