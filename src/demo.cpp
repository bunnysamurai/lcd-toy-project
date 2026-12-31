#include "demo.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string_view>

#include "common/rng.hpp"
#include "common/time_utils.hpp"
#include "common/utilities.hpp"
#include "gamepad/gamepad.hpp"
#include "platform/platform.hpp"
#include "platform/printf.hpp"
#include "platform/time.hpp"
#include "screen/TileDef.h"
#include "screen/constexpr_tile_utils.hpp"
#include "screen/gfx/shapes.hpp"
#include "screen/screen.hpp"

namespace demo
{

using clock = bsio::platform::steady_clock;

void fill_routine(const screen::Tile &tile) noexcept
{
    const auto dims{screen::get_virtual_screen_size()};
    for (size_t yy = 0; yy < dims.height; yy += tile.side_length)
    {
        for (size_t xx = 0; xx < dims.width; xx += tile.side_length)
        {
            screen::draw_tile(xx, yy, tile);
        }
    }
}

static constexpr std::array Demo_Palette{
    /* clang-format off */
  screen::Clut{.r = 0, .g = 0, .b = 0}, /* Black */
  screen::Clut{.r = 255, .g = 0, .b = 255}, /* Magenta */
  screen::Clut{.r = 255, .g = 255, .b = 0 }, /* Yellow */
  screen::Clut{.r = 0, .g = 255, .b = 0}, /* Green */
  screen::Clut{.r = 255, .g = 0, .b = 0}, /* Red */
  screen::Clut{.r = 0, .g = 255, .b = 255}, /* Cyan */
  screen::Clut{.r = 0, .g = 0, .b = 255}, /* Blue */
  screen::Clut{.r = 255, .g = 128, .b = 0 }, /* Orange? */
  screen::Clut{.r = 0, .g = 128, .b = 255}, /* Aquamarine? */
    /* clang-format on */
};
static constexpr uint32_t BLACK{0};
static constexpr uint32_t MAGENTA{1};
static constexpr uint32_t YELLOW{2};
static constexpr uint32_t GREEN{3};
static constexpr uint32_t RED{4};
static constexpr uint32_t CYAN{5};
static constexpr uint32_t BLUE{6};
static constexpr uint32_t ORANGE{7};
static constexpr uint32_t AQUA{8};

/* I think 8x8 tiles are okay? */
static constexpr auto magenta_data{embp::pfold(
    MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA,
    MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA,
    MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA,
    MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA,
    MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA, MAGENTA)};
static constexpr auto gold_data{
    embp::pfold(YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW,
                YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW,
                YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW,
                YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW,
                YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW, YELLOW)};
static constexpr auto emerald_data{
    embp::pfold(CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN,
                CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN,
                CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN,
                CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN, CYAN)};
static constexpr auto red_data{embp::pfold(
    RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED,
    RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED,
    RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED, RED)};
static constexpr auto green_data{embp::pfold(
    GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN,
    GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN,
    GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN,
    GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN, GREEN)};
static constexpr auto blue_data{
    embp::pfold(BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE,
                BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE,
                BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE,
                BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE, BLUE)};

constexpr screen::Tile blue{.side_length = 8, .format = screen::Format::RGB565_LUT4, .data = std::data(blue_data)};
constexpr screen::Tile green{.side_length = 8, .format = screen::Format::RGB565_LUT4, .data = std::data(green_data)};
constexpr screen::Tile red{.side_length = 8, .format = screen::Format::RGB565_LUT4, .data = std::data(red_data)};
constexpr screen::Tile magenta{
    .side_length = 8, .format = screen::Format::RGB565_LUT4, .data = std::data(magenta_data)};
constexpr screen::Tile gold{.side_length = 8, .format = screen::Format::RGB565_LUT4, .data = std::data(gold_data)};
constexpr screen::Tile emerald{
    .side_length = 8, .format = screen::Format::RGB565_LUT4, .data = std::data(emerald_data)};

void run_color_rando_art() noexcept
{
    gamepad::five::init();

    static constexpr std::array<screen::Tile, 4> tilelist{gold, green, gold, gold};
    const auto dims{screen::get_virtual_screen_size()};

    auto &&random_routine{[&](uint32_t rando_select) {
        if (rando_select == 0)
        {
            for (size_t yy = 0; yy < (dims.height >> 1); yy += tilelist[0].side_length)
            {
                for (size_t xx = 0; xx < (dims.width >> 1); xx += tilelist[0].side_length)
                {
                    const auto r{bsio::platform::prng() & 0b11};
                    const auto &rtile{tilelist[r]};
                    screen::draw_tile(xx, yy, rtile);
                    screen::draw_tile(dims.width - xx - rtile.side_length, yy, rtile);
                    screen::draw_tile(xx, dims.height - yy - rtile.side_length, rtile);
                    screen::draw_tile(dims.width - xx - rtile.side_length, dims.height - yy - rtile.side_length, rtile);
                }
            }
        }
        else if (rando_select == 1)
        {
            const auto r{bsio::platform::prng() & 0b1111};
            const auto color{(r & 0b11) + 1};
            screen::fill_screen(CYAN);

            for (uint32_t ii = 50; ii < 100; ii += 7)
            {
                screen::gfx::draw_line({.x = ii, .y = ii}, {.x = ii + 50, .y = ii}, color, 1 + (r >> 2));
                screen::gfx::draw_line({.x = ii, .y = ii}, {.x = ii, .y = ii + 50}, color, 1 + (r >> 2));
            }

            /* test all 8 octets */
            screen::gfx::draw_line({.x = 100, .y = 100}, {.x = 175, .y = 110}, color, 1);
            screen::gfx::draw_line({.x = 100, .y = 100}, {.x = 175, .y = 90}, color, 1);
            screen::gfx::draw_line({.x = 100, .y = 100}, {.x = 110, .y = 175}, color, 1);
            screen::gfx::draw_line({.x = 100, .y = 100}, {.x = 110, .y = 25}, color, 1);

            screen::gfx::draw_line({.x = 100, .y = 100}, {.x = 25, .y = 110}, color, 1);
            screen::gfx::draw_line({.x = 100, .y = 100}, {.x = 25, .y = 90}, color, 1);
            screen::gfx::draw_line({.x = 100, .y = 100}, {.x = 90, .y = 175}, color, 1);
            screen::gfx::draw_line({.x = 100, .y = 100}, {.x = 90, .y = 25}, color, 1);
        }
    }};

    screen::clear_screen();
    screen::set_format(screen::Format::RGB565_LUT4);
    screen::init_clut(std::data(Demo_Palette), std::size(Demo_Palette));
    screen::fill_screen(CYAN | (CYAN << 4));

    auto prev_time{clock::now()};
    uint32_t selection_idx{1};
    random_routine(selection_idx);
    while (true)
    {
        const auto now{clock::now()};
        if (clock::time_diff(prev_time, now) > clock::time_diff_t{2000000})
        {
            random_routine(selection_idx);
            prev_time = clock::increment_time_point(prev_time, clock::time_diff_t{2000000});
        }
        bsio::platform::sleep_for_ms(1);
        const auto state{gamepad::five::get()};
        if (state.etc)
        {
            break;
        }
        if (state.left || state.right)
        {
            selection_idx = (selection_idx + 1) & 0b1;
            screen::fill_screen(CYAN | (CYAN << 4));
        }
    }

    screen::melt(BLACK);

    gamepad::five::deinit();
}

struct Velocity
{
    int32_t dx;
    int32_t dy;
};
struct Position
{
    uint32_t x;
    uint32_t y;
};
void run_linebounce_screensaver() noexcept
{
    const auto dim{screen::get_virtual_screen_size()};

    rng::set_seed(0xBEDEBEDE);

    /* we'll use S18.14 format for the position and velocity */
    static constexpr int sf{10};
    std::array position{
        /* centered */
        Position{.x = 10 << 14, .y = 11 << 14},
        Position{.x = 20 << 14, .y = 300 << 14},
        Position{.x = 200 << 14, .y = 300 << 14},
        Position{.x = 200 << 14, .y = 30 << 14},

        /* outer */
        Position{.x = (10 << 14) + sf * 10000, .y = (11 << 14) + sf * 11000},
        Position{.x = (20 << 14) - sf * 10000, .y = (300 << 14) - sf * 11000},
        Position{.x = (200 << 14) + sf * 10000, .y = (300 << 14) + sf * 11000},
        Position{.x = (200 << 14) - sf * 10000, .y = (30 << 14) - sf * 11000},

        /* inner */
        Position{.x = (10 << 14) - sf * 10000, .y = (11 << 14) - sf * 11000},
        Position{.x = (20 << 14) + sf * 10000, .y = (300 << 14) + sf * 11000},
        Position{.x = (200 << 14) - sf * 10000, .y = (300 << 14) - sf * 11000},
        Position{.x = (200 << 14) + sf * 10000, .y = (30 << 14) + sf * 11000},
    };

    /* in pixels per update tick, in S18.14 format */
    std::array velocity{
        Velocity{.dx = 10000, .dy = 11000}, Velocity{.dx = -10000, .dy = -11000},
        Velocity{.dx = 10000, .dy = 11000}, Velocity{.dx = -10000, .dy = -11000},

        Velocity{.dx = 10000, .dy = 11000}, Velocity{.dx = -10000, .dy = -11000},
        Velocity{.dx = 10000, .dy = 11000}, Velocity{.dx = -10000, .dy = -11000},

        Velocity{.dx = 10000, .dy = 11000}, Velocity{.dx = -10000, .dy = -11000},
        Velocity{.dx = 10000, .dy = 11000}, Velocity{.dx = -10000, .dy = -11000},
    };

    static_assert(std::size(position) == std::size(velocity));

    screen::clear_screen();
    screen::set_format(screen::Format::RGB565_LUT4);
    screen::init_clut(std::data(Demo_Palette), std::size(Demo_Palette));
    screen::fill_screen(BLACK | (BLACK << 4));

    embp::timer<bsio::platform::steady_clock> button_timer{clock::time_diff_t{1000}};
    embp::timer<bsio::platform::steady_clock> update_timer{
        clock::time_diff_t{1 << 14}}; /* timer kicks every 1/60 seconds-ish. */
    embp::timer<bsio::platform::steady_clock> draw_timer{clock::time_diff_t{33'333}};
    embp::perf_timer<bsio::platform::steady_clock> compute_perf;
    embp::perf_timer<bsio::platform::steady_clock> draw_perf;
    std::array<screen::gfx::Point, std::size(position)> prvpoints{};
    std::array<screen::gfx::Point, std::size(position)> points{};
    std::array<uint32_t, 3> colorarray{RED, GREEN, BLUE}; /* one for each parallelogram */

    for (;;)
    {
        if (update_timer.elapsed())
        {
            compute_perf.tic();

            /* increment all points we are tracking */
            update_timer.increment();

            for (uint32_t ii = 0; ii < std::size(position); ++ii)
            {
                position[ii].x += velocity[ii].dx;
                if ((position[ii].x >> 14) >= dim.width)
                {
                    position[ii].x = velocity[ii].dx < 0 ? 0 : (dim.width - 1) << 14;
                    velocity[ii].dx = -velocity[ii].dx;
                    const auto r{rng::prng() & 0b11};
                    colorarray[ii / 4] = r + 1;
                }
                position[ii].y += velocity[ii].dy;
                if ((position[ii].y >> 14) >= dim.height)
                {
                    position[ii].y = velocity[ii].dy < 0 ? 0 : (dim.height - 1) << 14;
                    velocity[ii].dy = -velocity[ii].dy;
                    const auto r{rng::prng() & 0b11};
                    colorarray[ii / 4] = r + 1;
                }
                points[ii].x = position[ii].x >> 14;
                points[ii].y = position[ii].y >> 14;
            }
            compute_perf.toc();
        }

        if (draw_timer.elapsed())
        {
            draw_perf.tic();
            /* draw the points... each group of 4 are connected to each other
                there are smarter data-structures + algorithms that should make
                this better... need to think about that some more.

                My hint is: each point belongs in a connected group

            */

            std::array<bool, std::size(position)> point_changed{false};

            screen::pause_screen();

            for (uint32_t sqidx = 0; sqidx < (std::size(position) / 4); ++sqidx)
            {
                const uint32_t pointidx{sqidx * 4};

                /* index of which lines, if any, need to be redrawn */
                const std::array<bool, 4> redraw_this_line{[&]() {
                    std::array<bool, 4> result{false, false, false, false};
                    for (uint32_t ii = 0; ii < std::size(result); ++ii)
                    {
                        if (points[pointidx + ii] != prvpoints[pointidx + ii])
                        {
                            result[ii] |= true;
                            result[(ii - 1) & 0b11] |= true;
                            point_changed[pointidx + ii] = true;
                        }
                    }
                    return result;
                }()};

                /* draw the parallelogram */
                for (uint32_t lineidx = 0; lineidx < 4; ++lineidx)
                {
                    if (redraw_this_line[lineidx])
                    {
                        const uint32_t vrt1{pointidx + ((lineidx - 1) & 0b11)};
                        const uint32_t vrt2{pointidx + lineidx};
                        screen::gfx::draw_line(prvpoints[vrt1], prvpoints[vrt2], BLACK, 1);
                        screen::gfx::draw_line(points[vrt1], points[vrt2], colorarray[sqidx], 1);
                    }
                }
            }

            screen::resume_screen();

            for (uint32_t ii = 0; ii < std::size(point_changed); ++ii)
            {
                if (point_changed[ii])
                {
                    prvpoints[ii] = points[ii];
                }
            }

            draw_timer.reset();
            draw_perf.toc();
        }

        if (button_timer.elapsed())
        {
            button_timer.reset();
            const auto state{gamepad::five::get()};
            if (state.etc)
            {
                break;
            }
        }
    }

    /* print the perf results to the console */
    {
        const auto [mean_time_us, max_time_us, sample_count]{compute_perf.get_results()};
        const int rough_fps{1'000'000 / mean_time_us};
        printf("|      linebounce screensaver perfs     |\n");
        printf("|---------------------------------------|\n");
        printf("|       ** computing new points  **     |\n");
        printf("|-----------|-----------|-----|---------|\n");
        printf("| mu t (us) | maxt (us) | fps |    N    |\n");
        printf("|   %06llu  |   %06llu  | %03d | %07u |\n", mean_time_us, max_time_us, std::clamp(rough_fps, 0, 999),
               sample_count);
    }
    {
        const auto [mean_time_us, max_time_us, sample_count]{draw_perf.get_results()};
        const int rough_fps{1'000'000 / bsio::platform::to_integral_microseconds(mean_time_us)};
        printf("|---------------------------------------|\n");
        printf("|        ** drawing the lines **        |\n");
        printf("|-----------|-----------|-----|---------|\n");
        printf("| mu t (us) | maxt (us) | fps |    N    |\n");
        printf("|   %06llu  |   %06llu  | %03d | %07u |\n", mean_time_us, max_time_us, std::clamp(rough_fps, 0, 999),
               sample_count);
    }
}

void run_text_animation() noexcept
{
    if (!screen::set_console_mode())
    {
        return;
    }
    printf("+------------------+\n");
    printf("| Meven 2040 Demo! |\n");
    printf("+------------------+\n");
    bsio::platform::sleep_for_ms(1000);
    while (true)
    {
        // run an animation, by hand
        printf("C:\\> ");
        bsio::platform::sleep_for_ms(100);
        static constexpr std::string_view the_stuff{
            R"(This is a story all about how my life got switched turned upside down so take a minute just sit right there while I tell you howibecametheprince of a town called BelAir.)"};
        for (const auto c : the_stuff)
        {
            printf("%c", c);
            bsio::platform::sleep_for_ms(10);
        }
        bsio::platform::sleep_for_ms(100);
        printf("\n");
        bsio::platform::sleep_for_ms(20);
        printf("Bad batch file or command\n");
        bsio::platform::sleep_for_ms(50);
    }
}

enum struct TouchMachine
{
    WAIT,
    PEN_DOWN,
    PEN_UP
};

namespace
{

void initialize_cool_touch_demo() noexcept
{
    screen::clear_screen();
    screen::set_format(screen::Format::RGB565_LUT4);
    screen::init_clut(std::data(Demo_Palette), std::size(Demo_Palette));
    fill_routine(emerald);
    bsio::platform::sleep_for_ms(1000000);
}

[[nodiscard]] screen::TouchReport to_pixelspace(screen::TouchReport rawloc) noexcept
{
    /*
     * Screen is 320 columns and 240 rows
     * Translation for our rotated text console is:
     *  bottom row is x~=250
     *  top row is x~=3600
     *  left col is y~=350
     *  right col is y~=3850
     * For the native pixel display (i.e. our tiler):
     *  col 0 is x~=250
     *  col 239 is x~=3600
     *  row 0 is y~=350
     *  row 319 is y~=3850
     *
     * need to solve the linear system:
     *  y = mx + b
     * for both row and col:
     *  col = m_col * rawloc.x + b_col
     *  row = m_row * rawloc.y + b_row
     *
     * for col:
     * |  0  |   | 250   1  |   | m_col |
     * | 239 | = | 3600  1  | * | b_col |
     * for row:
     * |  0  |   | 350   1  |   | m_row |
     * | 319 | = | 3850  1  | * | b_row |
     *
     * using octave-cli ( via A\b ), yields:
     *  m_col = 0.071343
     *  b_col = -17.836
     *  m_row = 0.091143
     *  b_row = -31.9
     * we don't have a floating point unit, so fixed
     * point it is!
     */
    constexpr int32_t M_COL_S_24_8{18};
    constexpr int32_t B_COL_S_24_8{-4548};

    constexpr int32_t M_ROW_S_24_8{23};
    constexpr int32_t B_ROW_S_24_8{-8166};

    auto &&zclamp{[](int16_t val, int16_t hi) -> int16_t {
        if (val < 0)
        {
            return 0;
        }
        if (val > hi)
        {
            return hi;
        }
        return val;
    }};

    const auto raw_x{(M_COL_S_24_8 * static_cast<int32_t>(rawloc.x) + B_COL_S_24_8) >> 8};
    const auto raw_y{(M_ROW_S_24_8 * static_cast<int32_t>(rawloc.y) + B_ROW_S_24_8) >> 8};

    const auto dims{screen::get_virtual_screen_size()};
    return screen::TouchReport{
        .x = zclamp(raw_x, dims.width - 1), .y = zclamp(raw_y, dims.height - 1), .pen_up = rawloc.pen_up};
}

void undo_cool_touch_action(screen::TouchReport touch_loc) noexcept
{
    if (touch_loc.x < 0 || touch_loc.y < 0)
    {
        return;
    }
    touch_loc = to_pixelspace(touch_loc);
    const auto dims{screen::get_virtual_screen_size()};
    screen::draw_tile(dims.width - touch_loc.x - 1, dims.height - touch_loc.y - 1, emerald);
}

void take_cool_touch_action(screen::TouchReport touch_loc) noexcept
{
    touch_loc = to_pixelspace(touch_loc);
    const auto dims{screen::get_virtual_screen_size()};
    screen::draw_tile(dims.width - touch_loc.x - 1, dims.height - touch_loc.y - 1, red);
}

} // namespace

#if 0
static constexpr clock::time_diff_t DOUBLE_TAP_PERIOD_THRESHOLD_US{550 * 1000}; /* 100 ms? */
void run_touch_demo(TouchConfig cfg) noexcept
{
    /* sample about every 10 ms?
     * we should really setup a timer for this... */
    const auto TOUCH_POLL_INTERVAL_MS{cfg.touch_poll_interval_ms};
    dispConfigureTouch(cfg.touchcfg);

    initialize_cool_touch_demo();

    // screen::TouchReport touch_to_undo{.x = -1};
    clock::time_base_t time_since_last_pen_up{0};
    screen::TouchReport touch_since_last_pen_up{};
    screen::TouchReport touch;
    screen::TouchReport prv_touch;
    TouchMachine state{TouchMachine::WAIT};
    while (true)
    {
        switch (state)
        {
        case TouchMachine::WAIT:
            if (screen::get_touch_report(touch) && !touch.pen_up)
            {
                state = TouchMachine::PEN_DOWN;
                prv_touch = touch;
            }
            break;
        case TouchMachine::PEN_DOWN:
            if (screen::get_touch_report(touch))
            {
                if (touch.pen_up)
                {
                    state = TouchMachine::PEN_UP;
                }
                else
                {
                    prv_touch = touch;
                    take_cool_touch_action(prv_touch);
                }
            }
            break;
        case TouchMachine::PEN_UP:
            const auto now{clock::now()};
            const auto timediff{clock::time_diff(time_since_last_pen_up, now)};
            if (timediff < DOUBLE_TAP_PERIOD_THRESHOLD_US &&
                // timediff > DOUBLE_TAP_PERIOD_THRESHOLD_US / 2 &&
                std::abs(touch_since_last_pen_up.x - prv_touch.x) < 30 &&
                std::abs(touch_since_last_pen_up.y - prv_touch.y) < 30)
            {
                fill_routine(emerald);
            }
            else
            {
                // undo_cool_touch_action(touch_to_undo);
                take_cool_touch_action(prv_touch);
            }
            time_since_last_pen_up = now;
            touch_since_last_pen_up = prv_touch;
            state = TouchMachine::WAIT;
            // touch_to_undo = prv_touch;
        }
        bsio::platform::sleep_for_ms(TOUCH_POLL_INTERVAL_MS);
    }
}
#endif

} // namespace demo