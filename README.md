# ATACControllerPlugin

A ManiVault view for examining where high values of a selected point-data dimension occur across clusters. It is suitable for ATAC-derived scores and other scalar features, but the code operates on generic ManiVault `Points` and `Cluster` datasets.

## Analysis and interaction

Choose a point dataset, a cluster dataset, and—when the point dataset has multiple dimensions—a dimension to inspect. The computation selects the highest-valued 1% of points (a fixed proportion in the implementation), counts how many selected points belong to each cluster, and shows those counts as colored segments in a stacked bar chart. Clicking a segment selects the corresponding cluster in ManiVault. For meaningful counts, the cluster indices must refer to the same point ordering as the selected point dataset.

Chart controls cover stack orientation, rounded bars, segment values, axes/grid, highlight color, bar width/corner radius, and label font sizes. Some additional controls in the chart widget are currently disabled in the settings UI.

## Follow the implementation

- [`src/ATACControllerViewPlugin.cpp`](src/ATACControllerViewPlugin.cpp): view setup and chart click handling.
- [`src/Computation.cpp`](src/Computation.cpp): top-value selection, per-cluster counts, and selection updates.
- [`src/SettingsAction.cpp`](src/SettingsAction.cpp): dataset/dimension selectors and active chart controls.
- [`src/StackedBarChartWidget.cpp`](src/StackedBarChartWidget.cpp): custom-drawn stacked chart and interactions.
- [`PluginInfo.json`](PluginInfo.json): registered view metadata and dataset dependencies.
- [`CMakeLists.txt`](CMakeLists.txt): build dependencies and plugin installation.

## Build

Build with CMake 3.22+ in a ManiVault development environment with Qt 6 Widgets, WebEngineWidgets, Concurrent, and OpenGLWidgets, plus ManiVault Core, PointData, and ClusterData. The target requests C++20.

```powershell
cmake -S . -B build -DManiVault_INSTALL_DIR="C:/Path/To/ManiVault"
cmake --build build --config Release
```

## Build and test

This plugin is built from the source workspace with ManiVault Core and its declared Qt and data-plugin dependencies. Enable the workspace test option to build its GoogleTest suite and register it with CTest.

```powershell
cmake -S source -B build -DMV_BUILD_TESTING=ON
cmake --build build --config Release --target ATACControllerViewPlugin
ctest --test-dir build -R ATACControllerViewPluginStreamingApiGTest --output-on-failure
```

The streaming API contract test checks row-major view layout, row stride, and payload lifetime.

Run `cmake --build build --target lint_streaming_api` to check that requested plugin sources do not use legacy random-access point reads. The workspace `.clang-format` file defines the C++ formatting policy.

## License

This project is distributed under the GNU Lesser General Public License v3.0. See [LICENSE](LICENSE).
