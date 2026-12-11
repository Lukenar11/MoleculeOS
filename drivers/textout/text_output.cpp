/**
 * @brief Implements an driver for colored text-outputs.
 *
 * @copyright Copyright (c) 2026 Lukenar11 (Luke Matthes)
 * @license:  https://github.com/Lukenar11/MoleculeOS/blob/main/LICENSE
 * @author    Lukenar11 (Luke Matthes)
 *
 * @note
 */


#include "include/drivers/textout/text_output.hpp"


namespace drivers::textout
{
    /**
     * @brief Fills the screen with the specified symbol.
     *
     * @param symbol Symbol used to fill the screen.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the foreground or background color value is out of range.
     * 
     * @retval `SUCCESS`
     *          default case.
     */
    _API_
    [[nodiscard]]
    stdlib::status_t
    Text_Output::fill_screen(_IN_ const Text_Cell& symbol) 
                             noexcept {
        return driver_backend.fill_screen(symbol);
    }


    /**
     * @brief Outputs a character with a special fore and background color.
     * 
     * @param x      X-coordinate for the output
     * @param y      Y-coordinate for the output
     * @param symbol character output with the colors
     * 
     * @retval `OUT_OF_BOUNCE`
     *          If the X or Y - coordinate value is out of range.
     * 
     * @retval `INVALID_PARAMETER`
     *          If the foreground or background color value is out of range.
     * 
     * @retval `SUCCESS`
     *          default case
     */
    _API_
    [[nodiscard]]
    stdlib::status_t
    Text_Output::set_symbol_at(_IN_ const uint32_t x,
                               _IN_ const uint32_t y,
                               _IN_ const Text_Cell& symbol) noexcept {
        stdlib::status_t status = stdlib::Status_Code::SUCCESS;

        if (x >= Backend::screen_width() || 
            y >= Backend::screen_height()) [[unlikely]] {
            status = stdlib::Status_Code::OUT_OF_BOUNDS;
        }
        else [[likely]] {
            status = driver_backend.set_symbol_at(x, y, symbol);
        }

        return status;
    }


    /**
     * @brief Get the character and his color that was output at the 
     *        entered coordinate.
     * 
     * @param x X-coordinate of the outputted symbol
     * @param y Y-coordinate of the outputted symbol
     * 
     * @retval `OUT_OF_BOUNCE`
     *          If the X or Y - coordinate value is out of range.
     * 
     * @retval `SUCCESS`
     *          default case
     *          
     * @retval outputted character with the colors
     */
    _API_
    [[nodiscard]]
    stdlib::status_t
    Text_Output::get_symbol_at(_OUT_ Text_Cell& symbol,
                               _IN_  const uint32_t x,
                               _IN_  const uint32_t y) noexcept {
        stdlib::status_t status = stdlib::Status_Code::SUCCESS;

        symbol = {};

        if (x >= Backend::screen_width() || 
            y >= Backend::screen_height()) [[unlikely]] {
            status = stdlib::Status_Code::OUT_OF_BOUNDS;
        }
        else [[likely]] {
            symbol = driver_backend.get_symbol_at(x, y);
        }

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
    static
    uint32_t
    Text_Output::screen_width() noexcept {
        return Backend::screen_width();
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
    static
    uint32_t
    Text_Output::screen_height() noexcept {
        return Backend::screen_height();
    }
} // namespace drivers::textout
