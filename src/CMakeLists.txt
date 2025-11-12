add_executable(DroneTelemetrySim
    main.cpp
    MainWindow.cpp
    MainWindow.h
    Telemetry.h
    GpsFix.h
    DroneModel.cpp
    DroneModel.h
    Simulator.h
    Strategies.cpp
    Strategies.h
    SimulatorFactory.cpp
    SimulatorFactory.h
    SimulatorWorker.cpp
    SimulatorWorker.h
    Logger.cpp
    Logger.h
)

target_link_libraries(DroneTelemetrySim
    Qt6::Core
    Qt6::Widgets
)


set_target_properties(DroneTelemetrySim PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/src"
)
