/**
 * @brief Implements an driver for colored text-outputs.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#include "include/drivers/text_output.hpp"

#include <include/hal/text_mode.hpp>


namespace
{
    using namespace drivers;
    using namespace drivers::textout;

#ifdef _ARCHITECTURE_I386_
    hal::vga::Text_Mode driver_backend;
#else
#   error Architecture is not supported!
#endif
} // namespace


namespace drivers::textout
{
    /**
     * @brief Fills the screen with the specified symbol.
     *
     * @param filler_symbol Symbol used to fill the screen.
     * 
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_A`
     *          If the foreground or background color value is out of range.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_
    [[nodiscard]]
    status_t
    fill_screen(_IN_ const Text_Output_Char& filler_symbol) noexcept {
        return driver_backend.fill_screen(filler_symbol);
    }


    /**
     * @brief Outputs a character with a special fore and background color.
     * 
     * @param x      X coordinate for the output
     * @param y      Y coordinate for the output
     * @param color  character color
     * @param symbol character output with the colors
     * 
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_A`
     *          If `x` is greater then or equal to the screen width.
     * 
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_B`
     *          If `y` is greater then or equal to the screen height.
     * 
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_C`
     *          If the foreground or background color value is out of range.
     * 
     * @retval `status::SUCCESS`
     *          Default Case.
     */
    _API_
    [[nodiscard]]
    status_t
    set_symbol_at(_IN_ const uint32_t x,
                  _IN_ const uint32_t y,
                  _IN_ const Text_Output_Char& symbol) noexcept {
        status_t status = status::SUCCESS;

        if (x >= driver_backend.screen_width()) [[unlikely]] {
            status = status::INVALID_PARAMETER | status::flags::PARAM_B;
            goto cleanup;
        }

        if (y >= driver_backend.screen_height()) [[unlikely]] {
            status = status::INVALID_PARAMETER | status::flags::PARAM_C;
            goto cleanup;
        }

        status = driver_backend.set_symbol_at(x, y, symbol);

    cleanup:
        return status;
    }


    /**
     * @brief Get the char_t and his color that was output at the 
     *        entered coordinate.
     * 
     * @param symbol outputted char_t with the color
     * @param x      x coordinate of the outputted symbol
     * @param y      y coordinate of the outputted symbol
     * 
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_B`
     *          If `x` is greater or equal to the screen width.
     * 
     * @retval `status::INVALID_PARAMETER | status::flags::PARAM_C`
     *          If `y` is greater or equal to the screen height.
     * 
     * @retval `status::SUCCESS`
     *          Default case.
     */
    _API_
    [[nodiscard]]
    status_t
    get_symbol_at(_OUT_ Text_Output_Char& symbol,
                  _IN_  const uint32_t x,
                  _IN_  const uint32_t y) noexcept {
        status_t status = status::SUCCESS;

        symbol = {};

        if (x >= driver_backend.screen_width()) [[unlikely]] {
            status = status::INVALID_PARAMETER | status::flags::PARAM_B;
            goto cleanup;
        }

        if (y >= driver_backend.screen_height()) [[unlikely]] {
            status = status::INVALID_PARAMETER | status::flags::PARAM_C;
            goto cleanup;
        }

        symbol = driver_backend.get_symbol_at(x, y);

    cleanup:
        return status;
    }


    /**
     * @brief Gets the screen width.
     * 
     * @note Can be called without any driver initialisation.
     * 
     * @return width of the screen
     */
    _API_
    [[nodiscard]]
    uint32_t
    screen_width() noexcept {
        return driver_backend.screen_width();
    }


    /**
     * @brief Gets the screen height.
     * 
     * @note Can be called without any driver initialisation.
     * 
     * @return height of the screen
     */
    _API_
    [[nodiscard]]
    uint32_t
    screen_height() noexcept {
        return driver_backend.screen_height();
    }
} // namespace drivers::textout
