// (window\windowProps.h) This file is part of BLAF Core module.
// Licensed under the MIT License. See LICENSE file in the project root for full.

#ifndef BLAFCORE_WINDOW_WINDOWPROPS_H
#define BLAFCORE_WINDOW_WINDOWPROPS_H

/** @brief Specifies fullscreen modes for window. */
enum class FullscreenMode
{
	/** @brief Windowed mode. */
	Windowed			= 0,

	/** @brief Fullscreen mode. */
	Fullscreen			= 1,

	/** @brief Windowed but in fullscreen and without window's header. */
	WindowedFullscreen	= 2
};

/** @brief Structure of window properties. */
struct WindowProperties
{
	/** @name Window position
	*	@{
	*/

	/** @brief Position of window by X (Horizontal). */
	int32_t x = -1;

	/** @brief Position of window by Y (Vertical). */
	int32_t y = -1;

	/** @} */
	

	/** @name Window size
	*	@{
	*/

	/** @brief Width of window (Horizontal size). */
	int32_t width = 640;

	/** @brief Height of window (Vertical size). */
	int32_t height = 480;

	/** @} */


	/** @name Other window properties
	*	@{
	*/

	/** @brief On which monitor is window located. (If value is -1, window will be positioned on the primary monitor.) */
	uint8_t monitor = -1;

	/** @brief On which monitor is fullscren window located. (If value is -1, window will be positioned on the primary monitor.) */
	uint8_t monitorFullscreen = -1;

	/** @brief Fullscreen mode of window. */
	FullscreenMode fullscreenMode = FullscreenMode::Windowed;

	/** @brief Is Vsync of window enabled. */
	bool vsync = false;

	/** @brief Window title. */
	std::string title = "";

	/** @brief Is Maximize button disabled. */
	bool disableMaximize = true;

	/** @brief Is Minimize button disabled. */
	bool disableMinimize = false;

	/** @brief Is Window borders innactive. */
	bool disableBorders = false;

	/** @} */
};

struct MonitorProperties
{
	uint8_t monitorId = 0;

	int32_t width = 800;

	int32_t height = 600;

	uint16_t refreshRate = 60;

};

#endif