cmake_minimum_required(VERSION 3.12)
project(game VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(game
    main.cpp
    game_launcher.cpp
    game_engine.cpp
    input_handler.cpp
    key_bindings.cpp
    save_manager.cpp
    difficulty_settings.cpp
    single_file_log_policy.cpp
    split_file_log_policy.cpp
    standard_render_config.cpp
    file_render_config.cpp
    robot.cpp
    map_data.cpp
    cell.cpp
    robot_factory.cpp
    level_generator.cpp
    fixed_level_strategy.cpp
    endless_level_strategy.cpp
    visibility_system.cpp
    enemy_controller.cpp
    slow_status.cpp
    overload_status.cpp
    burn_status.cpp
    shield_status.cpp
    attack_boost_status.cpp
    item_pickup_status.cpp
    heal_ability.cpp
    teleport_ability.cpp
    around_attack_ability.cpp
    ranged_attack_ability.cpp
    health_item.cpp
    energy_item.cpp
    attack_boost_item.cpp
    inventory.cpp
)