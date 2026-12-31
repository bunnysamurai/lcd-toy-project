cmake_minimum_required(VERSION 3.19)

set_property(CACHE CHIPPIE_GENDER PROPERTY STRINGS "male" "female")

# application

add_executable(${PROJECT_NAME} 
    main.cpp
    common/rng.cpp
    demo.cpp
    snake/snake.cpp
    tetris/tetris.cpp
    revenge/revenge.cpp
    ShellCmd_Menu.cpp
    # chippie :)
    chippie/chippie.cpp
    chippie/state/state.cpp
    chippie/state/game_logic.cpp
    chippie/events/event.cpp
    chippie/entities/basic_entity.cpp
    chippie/entities/moveable_block.cpp
    chippie/entities/chippie_entity.cpp
    chippie/entities/purple_ball.cpp
    chippie/entities/centipede.cpp
    chippie/entities/blue_tank.cpp
    chippie/entities/fire_dancer.cpp
    chippie/entities/water_glider.cpp
    chippie/entities/frog_monster.cpp
    chippie/entities/cyan_stick_ball.cpp
    chippie/entities/bacteria.cpp
    chippie/entities/blob.cpp
    chippie/render/paint_utils.cpp
    chippie/state/chippie_inventory.cpp
    chippie/state/terrain_effects.cpp
    chippie/state/red_brown_buttons.cpp
    chippie/state/teleporter.cpp
    chippie/textures/texture.cpp
    chippie/levels/level.cpp
    chippie/levels/level_1.cpp
    chippie/levels/level_2.cpp
    chippie/levels/level_3.cpp
    chippie/levels/level_4.cpp
    chippie/levels/level_5.cpp
    chippie/levels/level_6.cpp
    chippie/levels/level_7.cpp
    chippie/levels/level_8.cpp
    chippie/levels/level_9.cpp
    chippie/levels/level_10.cpp
    chippie/levels/level_11.cpp
    chippie/levels/level_12.cpp
    chippie/levels/level_13.cpp
    chippie/levels/level_14.cpp
    chippie/levels/level_15.cpp
    chippie/levels/level_16.cpp
    chippie/levels/level_17.cpp
    chippie/levels/level_18.cpp
    chippie/levels/level_19.cpp
    chippie/levels/level_20.cpp
    chippie/levels/level_21.cpp
    chippie/levels/level_22.cpp
    chippie/levels/level_23.cpp
    chippie/levels/level_24.cpp
    chippie/levels/level_25.cpp
    chippie/levels/level_26.cpp
    chippie/levels/level_27.cpp
    chippie/levels/level_28.cpp
    chippie/levels/level_29.cpp
    chippie/levels/level_30.cpp
    chippie/levels/level_31.cpp
    chippie/levels/level_32.cpp
    chippie/levels/level_33.cpp
    chippie/levels/level_34.cpp
    chippie/levels/level_35.cpp
    chippie/levels/level_36.cpp
    chippie/levels/level_37.cpp
    chippie/levels/level_38.cpp
    chippie/levels/level_39.cpp
    chippie/levels/level_40.cpp
    chippie/levels/level_41.cpp
    chippie/levels/level_42.cpp
    chippie/levels/level_43.cpp
    chippie/levels/level_44.cpp
    chippie/levels/level_45.cpp
    chippie/levels/level_46.cpp
    chippie/levels/level_47.cpp
    chippie/levels/level_48.cpp
    chippie/levels/level_49.cpp
    chippie/levels/level_50.cpp
    chippie/levels/level_51.cpp
    chippie/levels/level_52.cpp
    chippie/levels/level_53.cpp
    chippie/levels/level_54.cpp
    chippie/levels/level_55.cpp
    chippie/levels/level_56.cpp
    chippie/levels/level_57.cpp
    chippie/levels/level_58.cpp
    chippie/levels/level_59.cpp
    chippie/levels/level_60.cpp
    chippie/levels/level_61.cpp
    chippie/levels/level_62.cpp
    chippie/levels/level_63.cpp
    chippie/levels/level_64.cpp
    chippie/levels/level_65.cpp
    chippie/levels/level_66.cpp
    chippie/levels/level_67.cpp
    chippie/levels/level_68.cpp
    chippie/levels/level_69.cpp
    chippie/levels/level_70.cpp
    chippie/levels/level_71.cpp
    chippie/levels/level_72.cpp
    chippie/levels/level_73.cpp
    chippie/levels/level_74.cpp
    chippie/levels/level_75.cpp
    chippie/levels/level_76.cpp
    chippie/levels/level_77.cpp
    chippie/levels/level_78.cpp
    chippie/levels/level_79.cpp
    chippie/levels/level_80.cpp
    chippie/levels/level_81.cpp
    chippie/levels/level_82.cpp
    chippie/levels/level_83.cpp
    chippie/levels/level_84.cpp
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)
target_compile_options(${PROJECT_NAME} PRIVATE -O3)
target_link_options(${PROJECT_NAME} PRIVATE -flto)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_LIST_DIR})
if( CHIPPIE_GENDER STREQUAL "female" )
    message(STATUS "Chippie is a girl")
    target_compile_definitions(${PROJECT_NAME} PRIVATE -DCHIPPIE_IS_GIRL)
else()
    message(STATUS "Chippie is a boy")
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE 
    # pico_stdlib 
    # pico_multicore
    # pico_rand
    bsio
    ben_shell
)

if( NOT PLATFORM_CONFIG STREQUAL "desktop" )
    pico_add_extra_outputs(${PROJECT_NAME})

    # add elf-size-analyze and size -A -d to generate reports

    add_custom_command(TARGET ${PROJECT_NAME} 
        POST_BUILD
        COMMAND 
            elf-size-analyze -HaR ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf -W > ram_report.html
    )
    add_custom_command(TARGET ${PROJECT_NAME} 
        POST_BUILD
        COMMAND 
            elf-size-analyze -HaF ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf -W > ROM_report.html
    )
    add_custom_command(TARGET ${PROJECT_NAME} 
        POST_BUILD
        COMMAND 
            size -A -d ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf > sections_report.md
    )
    # add_custom_target(${PROJECT_NAME}_reports ALL DEPENDS )
endif()