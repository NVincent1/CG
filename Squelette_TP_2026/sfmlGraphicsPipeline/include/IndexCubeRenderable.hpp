#ifndef INDEX_CUBE_RENDERABLE_HPP
#define INDEX_CUBE_RENDERABLE_HPP

#include "Renderable.hpp"
#include <vector>
#include <glm/glm.hpp>

class IndexCubeRenderable : public Renderable
{
    public:
        ~IndexCubeRenderable();
        IndexCubeRenderable( ShaderProgramPtr program );

    private:
        void do_draw();

        void rendertriangle(int i);

        std::vector< glm::vec3 > m_positions;
        std::vector< glm::vec4 > m_vcolors;
        unsigned int m_pBuffer;
        unsigned int m_cBuffer;

        glm::mat4 m_model;
};

typedef std::shared_ptr<IndexCubeRenderable> IndexCubeRenderablePtr;

#endif
