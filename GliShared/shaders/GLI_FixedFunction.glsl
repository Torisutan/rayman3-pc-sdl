// What both shaders read: GLI_SHR_tdstDrawBlock_ and GLI_SHR_tdstLightBlock_ of GliShared/GLI_FixedFunction.h.
// The compiler of the Vulkan driver defines VULKAN; the OpenGL driver puts its #version in front.

#ifdef VULKAN
#define M_PLACE(n) layout(location = n)
#define M_BLOCK(n, Name) layout(std140, set = 0, binding = n) uniform Name {
#define M_IN_BLOCK
#define M_END_BLOCK };
#define M_TEXTURE(n) layout(set = 0, binding = 2 + n)
#else
#define M_PLACE(n)
#define M_BLOCK(n, Name)                // single uniforms: with OpenGL a block for each draw took half as long again
#define M_IN_BLOCK uniform
#define M_END_BLOCK
#define M_TEXTURE(n)
#endif

M_BLOCK(0, GLI_DrawBlock)
M_IN_BLOCK mat4 u_WorldView;
M_IN_BLOCK mat4 u_Projection;
M_IN_BLOCK mat4 u_Normals;
M_IN_BLOCK mat4 u_TextureMatrix[4];
M_IN_BLOCK vec4 u_Viewport;            // left, top, width, height
M_IN_BLOCK ivec4 u_Vertex;             // position is x, y, z and 1/w on the screen; has a colour; normalize; lighting
M_IN_BLOCK ivec4 u_ColorSource;        // ambient, diffuse, emissive: 1 colour of the vertex, 0 of the material
M_IN_BLOCK vec4 u_MaterialAmbient;
M_IN_BLOCK vec4 u_MaterialDiffuse;
M_IN_BLOCK vec4 u_MaterialEmissive;
M_IN_BLOCK vec4 u_Ambient;
M_IN_BLOCK vec4 u_FogColor;
M_IN_BLOCK vec4 u_FogRange;            // start, end; the reference of the alpha test
M_IN_BLOCK ivec4 u_Tests;              // fog; alpha test, its comparison
M_IN_BLOCK ivec4 u_StageCoord[4];      // number of coordinates; 1: from the normal; 1: with the matrix
M_IN_BLOCK ivec4 u_StageColor[4];      // operation, two arguments; 1: there is a texture
M_IN_BLOCK ivec4 u_StageAlpha[4];      // operation, two arguments
M_END_BLOCK
