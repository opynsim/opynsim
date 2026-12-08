# liboscar-demos: A library containing democode for `liboscar`

`liboscar-demos` is a library target that exposes various tech demos
as `osc::Widget`s that can be shown standalone or composed into a larger UI.

Most of this democode exercises `liboscar`'s graphics API, with a
big chunk of the democode derived from the content of [Learn OpenGL](https://learnopengl.com/),
because the `liboscar` graphics API was developed incrementally from
scratch in OpenGL (it only later adopted a backend-agnostic design).
