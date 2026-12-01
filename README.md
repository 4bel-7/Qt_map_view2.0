# QGSMapView2.0

A desktop GIS mapping application built in **C++17** using **Qt Widgets** and the **QGIS C++ API** (`qgis_core`, `qgis_gui`). It provides interactive map navigation, raster and vector layer loading, in-memory vector layer creation, geometry digitizing with live rubber-band previews, coordinate jumping, and vector file export.

## Features

- **Layer Management (`LayerManager`)**
  - Open raster layers (`.tif`, `.tiff`) via GDAL and vector layers (`.shp`, `.geojson`, `.kml`) via OGR.
  - Create temporary in-memory vector layers (`Point`, `Line`, `Polygon`) aligned with the active map CRS (defaulting to `EPSG:4326`).
  - Export active vector layers to **ESRI Shapefile (`.shp`)**, **GeoJSON (`.geojson`)**, or **KML (`.kml`)** using `QgsVectorFileWriter`.
- **Interactive Digitizing (`DigitizeTool`)**
  - Custom `QgsMapTool` supporting **Point** (single left-click), **Line** (left-click vertices, right-click to finish), and **Polygon** (left-click vertices, right-click to finish) modes.
  - Real-time `QgsRubberBand` vertex preview while drawing.
  - Built-in guardrails in `MainWindow` to verify an active layer exists and matches the selected geometry type before digitizing.
- **Coordinate Navigation (`GeoJump` & `PinMarker`)**
  - Jump directly to validated Latitude (`-90` to `90`) and Longitude (`-180` to `180`) coordinates with automatic CRS transformation.
  - Centers the map canvas at `1:3,500,000` scale and drops a custom `PinMarker` (`QgsMapCanvasItem`) at the target location.
- **Map Controls & Status Telemetry (`MainWindow`)**
  - Zoom In, Zoom Out (clamped to full layer extent), Fit to Screen, Rotate Left/Right (`15°` steps), and Reset North (`0°`).
  - Live status bar readouts for cursor Latitude/Longitude, current map scale, and active Coordinate Reference System (CRS).

## Project Structure

- `QGSMapView.pro` — qmake project configuration linking Qt (`core`, `gui`, `widgets`, `xml`, `svg`) and QGIS (`qgis_core`, `qgis_gui`) libraries.
- `main.cpp` — Initializes `QgsApplication`, loads the startup base map (`world.tif`), and launches the main window.
- `mainwindow.h` / `mainwindow.cpp` / `mainwindow.ui` — Main application window, toolbar/menu actions, status bar telemetry, and tool guardrails.
- `layermanager.h` / `layermanager.cpp` — Handles file loading, memory layer creation, feature insertion, and vector export.
- `Digitizetool.h` / `Digitizetool.cpp` — Custom `QgsMapTool` and `QgsRubberBand` digitizing workflow.
- `Geojump.h` / `Geojump.cpp` — Coordinate lookup dialog, CRS transformation, and custom map pin marker.
- `Resources.qrc` — Embedded toolbar and navigation icons.

## Tech Stack

- **Language:** C++17
- **Frameworks & SDKs:** Qt Widgets, QGIS C++ API (`qgis_core`, `qgis_gui`)
- **Build System:** qmake (MSYS2 / MinGW-w64)
