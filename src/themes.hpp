#pragma once
#include <vector>

// ============================================================
//  THEME DATA. All object IDs and color channels live here.
//  IDs are best guesses: check each one in the editor
//  (build menu -> search by ID) and swap in what you like.
//  Colors: each theme tints with color channels baseCh..baseCh+3.
//  Define those channels in your level (or let a later version do it).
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
	float floaterDensity;       // floaters per solid cell
	float bigDensity;           // big pieces per solid cell
	bool  randomRotation;       // spin floaters randomly
	bool  glitch;               // weirdcore: duplicate, offset, jitter things
	float edgeScaleJitter;      // random size variation on edge pieces
};

inline const std::vector<Theme>& themes() {
	static const std::vector<Theme> t = {
		{ "Hell",
		  /*top*/  {8, 39, 1717},         // spikes + flame-ish pieces
		  /*side*/ {39},
		  /*hang*/ {39, 8},               // stalactites (flipped)
		  /*float*/{1764, 1764},          // embers
		  /*big*/  {1764},                // blood moon
		  200, .2f, .7f, 3.f, 5.f, .35f, .01f, true, false, .3f },

		{ "Void",
		  {40}, {40}, {40},
		  {1764, 1764},                   // dim drifting specks
		  {1764},                         // black hole / eclipse ring
		  210, .1f, .5f, 4.f, 8.f, .2f, .015f, false, false, .2f },

		{ "Galaxy",
		  {40}, {40}, {},
		  {1764, 1764, 1764},             // stars
		  {1764, 1764},                   // planets (add a ring piece for Saturn-likes)
		  220, .1f, .6f, 2.f, 6.f, .6f, .04f, true, false, .1f },

		{ "Heaven",
		  {40, 1764},                     // cloud caps
		  {40}, {1764},                   // wispy drips of light
		  {1764, 1764},                   // sparkles / feathers
		  {1764},                         // halos / light rays
		  230, .2f, .6f, 3.f, 6.f, .3f, .02f, true, false, .3f },

		{ "Nature",
		  {40, 1764, 1764},               // grass blades, flowers, bushes
		  {1764},                         // moss
		  {1764, 1764},                   // vines
		  {1764, 1764},                   // leaves, petals
		  {1764},                         // trees / big plants
		  240, .3f, .8f, 1.5f, 3.f, .25f, .03f, true, false, .4f },

		{ "Weirdcore",
		  {40, 8, 1764},                  // wrong things in the wrong places
		  {40, 1764}, {1764, 1764},
		  {1764, 1764, 1764},             // eyes, smileys, teeth, floating doors
		  {1764},                         // huge staring eye / endless hallway
		  250, .3f, 1.2f, 4.f, 9.f, .5f, .03f, true, true, .9f },
	};
	return t;
}
