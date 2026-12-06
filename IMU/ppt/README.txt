IMU tilt Beamer slides
======================

Files:
- imu_tilt_slides.tex       Four-slide Beamer source
- aligned_frames.svg        editable vector diagram, slide 2
- tilted_frames.svg         editable vector diagram, slide 3
- specific_force_components.svg  editable vector diagram, slide 4

Compile:
  lualatex --shell-escape imu_tilt_slides.tex
(or pdflatex --shell-escape, if your TeX installation supports it)

The LaTeX `svg` package invokes Inkscape to convert SVG graphics for inclusion.
Keep the SVG files in the same directory as the .tex file.

The SVGs are plain vector XML and can be edited in Inkscape, Illustrator,
Affinity Designer, or a text editor.

Sign convention:
- Earth/body axes are right-handed, x forward, y lateral, z upward when level.
- theta > 0 is defined as the body x-axis pointing downward.
- With these axes, this corresponds to a positive right-hand rotation about +y
  in the standard active rotation matrix R_y(theta). When the x-z plane is
  drawn with x to the right and z upward, the downward tilt appears clockwise
  when viewed from +y. This viewing-direction detail is stated explicitly to
  avoid a sign-convention ambiguity.
