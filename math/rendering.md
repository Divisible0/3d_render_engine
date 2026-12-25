# Rendering
OpenGL draws surfaces as triangles. We give OpenGL the corners of these triangles, points in space called vertices. More complex objects are built from many triangles.
To render these triangles, the vertices are sent through a `rendering pipeline`:

![OpenGL rendering pipeline|637](../assets/images/opengl-pipeline.svg)

Each vertex consists of 10 components: 3 for the position, 4 for the color and 3 for the normal.

$$
\text{vertex} = (\underbrace{x, y, z}_{\text{position}}, \ \underbrace{r, g, b, a}_{\text{color}}, \ \underbrace{n_x, n_y, n_z}_{\text{normal}})
$$

## Vertex shader
The `vertex shader` processes each vertex separately. It first adds a fourth component with the value 1 to the position, which allows the object to be translated and makes perspective possible. It then transforms this vector with three matrices: first the `model` matrix, then the `view` matrix and finally the `projection` matrix. The result is written to `gl_Position`, a variable that OpenGL passes on to the next stage of the rendering pipeline.

### Add fourth component

$$
\vec{v} = \begin{pmatrix} x \\ y \\ z \end{pmatrix} \ \rightarrow \ \vec{v}_{model} = \begin{pmatrix} x \\ y \\ z \\ 1 \end{pmatrix}
$$

### The matrices
The model matrix $M$ places the object in 3D space, the view matrix $V$ moves everything relative to the camera and the projection matrix $P$ prepares the vertex for perspective. The values below are simplified examples, not the ones the engine uses:

$$
M = \begin{pmatrix} 1 & 0 & 0 & 2 \\ 0 & 1 & 0 & 3 \\ 0 & 0 & 1 & 0 \\ 0 & 0 & 0 & 1 \end{pmatrix} \quad V = \begin{pmatrix} 1 & 0 & 0 & 0 \\ 0 & 1 & 0 & 0 \\ 0 & 0 & 1 & -10 \\ 0 & 0 & 0 & 1 \end{pmatrix} \quad P = \begin{pmatrix} 1 & 0 & 0 & 0 \\ 0 & 1 & 0 & 0 \\ 0 & 0 & -1.02 & -2.02 \\ 0 & 0 & -1 & 0 \end{pmatrix}
$$

### Multiplication
For the example vertex $x = y = z = 1$:

$$
\vec{v}_{clip} = P \cdot V \cdot M \cdot \vec{v}_{model} = \begin{pmatrix} 3 \\ 4 \\ 7.16 \\ 9 \end{pmatrix}
$$

The matrices are applied in the order model, view, projection, so the formula is read from right to left. In the vertex shader this is a single line:

```glsl
gl_Position = projection * view * model * vec4(aPos, 1.0);
```

## Primitive assembly and rasterization
These two stages are done by OpenGL itself, which is why I will not elaborate on them. Primitive assembly groups every three vertices into a triangle, which is then clipped to the visible area. It is then divided by the 4th component to create perspective and converted to pixel coordinates. Rasterization determines which pixels are covered by the triangle.

## Fragment shader
The `fragment shader` runs for each pixel that a triangle covers. It calculates the perceived color of the pixel from its assigned color and the direction to the light. In this case, the light sits at the position of the camera.

### Normalize the normal
The normal is normalized l so that I can use it in the dot product:

$$
\hat{N} = \frac{\vec{N}}{|\vec{N}|}
$$

### Direction to the light
The vector from the position of the pixel $\vec{p}$ to the position of the light $\vec{l}$, also normalized:

$$
\hat{L} = \frac{\vec{l} - \vec{p}}{|\vec{l} - \vec{p}|}
$$

### Brightness

$$
d = 0.5 \cdot (\hat{N} \cdot \hat{L}) + 0.5
$$

The dot product is 1 if the surface faces the light, 0 if the light grazes it and -1 if it faces away, so $d$ goes from 1 to 0.

### Color of the pixel
The brightness, the light color and the object color are multiplied component by component:

$$
c_{out} = d \cdot c_{light} \odot c_{object}
$$

where $\odot$ is component-wise multiplication (red with red, green with green, blue with blue).

In the fragment shader:

```glsl
vec3 N = normalize(fragNormal);
vec3 L = normalize(lightPos - fragPos);
float diff = 0.5 * dot(N, L) + 0.5;
vec3 light = diff * lightColor;
screenColor = vec4(light * fragmentColor.rgb, fragmentColor.a);
```

## Tests and blending
These stages are again done by OpenGL itself. The depth test makes sure that front surfaces hide the ones behind them. Blending mixes a transparent color with the color already there.

## Framebuffer
The framebuffer is the memory that holds the color and depth of every pixel. After all triangles are drawn, the finished image is swapped onto the screen.
