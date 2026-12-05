#version 3.8;
global_settings { assumed_gamma 1 }
camera { orthographic location <0.5,0.5,-3> look_at <0.5,0.5,0> right x up y }
box { <0,0,0>,<1,1,0.1> pigment { image_map { jpeg "bench/codec.jpg" once } } finish { emission 1 diffuse 0 } }
