/**
 * @file FourByFour_Move.h
 * @brief Definition of a move in the 4x4 game variant
 * @author Hossam A.Menem @hossammenem
 * @date 2025
 * @version 1.0
 *
 * @details
 * Unlike standard Tic-Tac-Toe where moves are simply placed on an empty spot,
 * this variant involves moving pieces from a source location to a destination.
 * This class extends the standard Move class to include source coordinates.
 */

#pragma once

#include "../../BoardGame_Classes.h"

/**
 * @class FourByFour_Move
 * @brief Represents a movement action from one cell to another
 *
 * This class encapsulates the data required to move a piece on the 4x4 board.
 * It stores both the source coordinates (where the piece is currently) and
 * the destination coordinates (where the piece is going).
 */
class FourByFour_Move : public Move<char>
{
	int src_x; ///< Row index of the piece's starting position
	int src_y; ///< Column index of the piece's starting position

public:
	/**
	 * @brief Constructs a move object
	 * @param source_x Row index of the source cell
	 * @param source_y Column index of the source cell
	 * @param dest_x Row index of the target cell
	 * @param dest_y Column index of the target cell
	 * @param symbol The player's symbol ('X' or 'O')
	 */
	FourByFour_Move(int source_x, int source_y, int dest_x, int dest_y, char symbol)
			: Move<char>(dest_x, dest_y, symbol), src_x(source_x), src_y(source_y) {}

	/** @brief Get the source row index */
	int get_src_x() const { return src_x; }

	/** @brief Get the source column index */
	int get_src_y() const { return src_y; }

	/** @brief Get the destination row index (alias for standard Move x) */
	int get_dst_x() const { return get_x(); }

	/** @brief Get the destination column index (alias for standard Move y) */
	int get_dst_y() const { return get_y(); }
};