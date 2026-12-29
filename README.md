# Zone of Inhibition Analyzer

**ZOIA** is a tool that can find the area of the zone of inhibition, without assuming that its shape is perfectly circular, instead of measuring the diameter.

### Why

When I was taking a biology class, I needed to do a final project that required me to measure the zone of inhibition. While measuring it, I realized that I got different results every time I measured it. At that time, I was also taking multivariable calculus and linear algebra classes. I learned about Green's theorem and linear transformations, which inspired me to start this project. This whole project started with one question: "What if we could calculate the area using only the boundary with Green's theorem?"

### Structure
```
zoia/
	external/            
		stb_image.h      # Image loading utility
		
	include/              
		bfs.hpp          # BFS Declaration
		component.hpp    # Pixel Coordinate struct
		rgb.hpp          # RGB class
		
	src/                
		bfs.cpp          # BFS template Definition
		main.cpp
```