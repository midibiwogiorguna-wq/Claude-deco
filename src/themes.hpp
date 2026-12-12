#pragma once
#include <vector>

// ============================================================
//  THEME DATA. All object IDs and color channels live here.
//
//  Everything the mod places is flagged "No Touch", so it never
//  collides or hurts. Still, only put decoration IDs in these lists
//  (no triggers, portals, orbs or pads).
//
//  IDs currently used are the safe ones I could verify:
//    1    basic block          40   slab
//    131  small cloud          406-408  small grass
//    461-466  bushes
//  They are stand-ins. Send the IDs of the decos you actually want
//  for each theme and they go right here.
//
//  Colors: each theme tints with color channels baseCh..baseCh+3
//  (only if "Use Theme Color Channels" is on in the mod settings).
// ============================================================

struct Theme {
	const char* name;
	std::vector<int> top;       // exposed top edges (grass, flames, clouds)
	std::vector<int> side;      // exposed left/right edges
	std::vector<int> hang;      // hangs from exposed undersides (vines, stalactites, drips)
	std::vector<int> floaters;  // small scattered background bits (stars, embers, petals, eyes)
	std::vector<int> big;       // rare large background pieces (planets, moons, halos, giant eyes)
	int   baseCh;               // first color channel for this theme
	float scaleMin, scaleMax;   // scale range for floaters
	float bigScaleMin, bigScaleMax;
	float floaterDensity;       // floaters per background cell (scaled by Density)
	float bigDensity;           // big pieces per background cell
	bool  randomRotation;       // spin floaters randomly
	bool  glitch;               // weirdcore: duplicate, offset, jitter things
	float edgeScaleJitter;      // random size variation on edge pieces
};

inline const std::vector<Theme>& themes() {
	static const std::vector<Theme> t = {
		{ "Hell",
		  /*top*/  {40},
		  /*side*/ {40},
		  /*hang*/ {40},
		  /*float*/{1, 40},               // embers / debris
		  /*big*/  {1},                   // blood moon
		  200, .2f, .7f, 3.f, 5.f, .35f, .01f, true, false, .3f },

		{ "Void",
		  {40}, {}, {40},
		  {1},                            // drifting specks
		  {1},                            // eclipse
		  210, .1f, .5f, 4.f, 8.f, .2f, .015f, false, false, .2f },

		{ "Galaxy",
		  {40}, {}, {},
		  {1},                            // stars
		  {1},                            // planets (needs round deco IDs)
		  220, .1f, .6f, 2.f, 6.f, .6f, .04f, true, false, .1f },

		{ "Heaven",
		  {131},                          // cloud caps
		  {}, {131},
		  {131},                          // drifting clouds
		  {131},                          // big clouds
		  230, .2f, .6f, 3.f, 6.f, .3f, .02f, false, false, .3f },

		{ "Nature",
		  {406, 407, 408},                // grass
		  {}, {461, 462, 463},            // bushes
		  {},
		  {},
		  240, .3f, .8f, 1.5f, 3.f, .25f, .03f, true, false, .4f },

		{ "Weirdcore",
		  {131, 406},                     // wrong things in the wrong places
		  {40}, {131},
		  {131, 1, 40},
		  {131},
		  250, .3f, 1.2f, 4.f, 9.f, .5f, .03f, true, true, .9f },
	};
	return t;
}
