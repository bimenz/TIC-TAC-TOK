#pragma once

#include "../../BoardGame_Classes.h"

class FourByFour_Move : public Move<char> {
	int src_x;
	int src_y;

public:
	FourByFour_Move(int source_x, int source_y, int dest_x, int dest_y, char symbol)
	    : Move<char>(dest_x, dest_y, symbol), src_x(source_x), src_y(source_y) {}

	int get_src_x() const { return src_x; }
	int get_src_y() const { return src_y; }
	int get_dst_x() const { return get_x(); }
	int get_dst_y() const { return get_y(); }
};


