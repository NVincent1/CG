#include "./../include/IndexCubeRenderable.hpp"
#include "./../include/gl_helper.hpp"
#include "./../include/log.hpp"
#include "./../include/Utils.hpp"

#include <glm/gtc/type_ptr.hpp>
#include <GL/glew.h>

std::vector<glm::vec3> faces = {{0,1,2},{0,2,3},{2,3,4},{0,1,3},{1,3,5},{2,6,1},{2,6,4},{4,6,7},{1,6,7},{1,5,7},{3,4,7},{3,5,7}};

IndexCubeRenderable::IndexCubeRenderable(ShaderProgramPtr shaderProgram)
  : Renderable(shaderProgram), m_pBuffer(0), m_cBuffer(0)
{
	// Build the geometry : just a simple triangle for now
	m_positions.push_back( glm::vec3 (0 ,0 ,0) );
	m_positions.push_back( glm::vec3 (1 ,0 ,0) );
	m_positions.push_back( glm::vec3 (0 ,1 ,0) );
	m_positions.push_back( glm::vec3 (0 ,0 ,1) );
	m_positions.push_back( glm::vec3 (0 ,1 ,1) );
	m_positions.push_back( glm::vec3 (1 ,0 ,1) );
	m_positions.push_back( glm::vec3 (1 ,1 ,0) );
	m_positions.push_back( glm::vec3 (1 ,1 ,1) );

	for (int i = 0 ; i < m_positions.size() ; i++) {
		glm::vec4 c = {m_positions[i][0], m_positions[i][1], m_positions[i][2], 0};
		m_vcolors.push_back(c);
	}

	// Set the model matrix to identity
	m_model = glm::mat4(1.0);
	
}

void IndexCubeRenderable::rendertriangle(int i) {
	std::vector<glm::vec3> vertices;
	std::vector<glm::vec4> color;
	for (int j = 0 ; j < 3 ; j++) {
		vertices.push_back(m_positions[faces[i][j]]);
		color.push_back(m_vcolors[faces[i][j]]);
	}
	//Create buffers
	glcheck(glGenBuffers(1, &m_pBuffer)); //vertices

	// Filling buffers
	//Activate buffer and send data to the graphics card
	glcheck(glBindBuffer(GL_ARRAY_BUFFER, m_pBuffer));
	glcheck(glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW));

	glcheck(glGenBuffers(1, &m_cBuffer));
	glcheck(glBindBuffer(GL_ARRAY_BUFFER, m_cBuffer));
	glcheck(glBufferData(GL_ARRAY_BUFFER, color.size()*sizeof(glm::vec4), color.data(), GL_STATIC_DRAW));
	
	// Drawing triangles
    int positionLocation = m_shaderProgram->getAttributeLocation("vPosition");
    int colorLocation = m_shaderProgram->getAttributeLocation("vColor");
    // int normalLocation = m_shaderProgram->getAttributeLocation("vNormal");
    int modelLocation = m_shaderProgram->getUniformLocation("modelMat");

	glcheck(glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(getModelMatrix())));

	glcheck(glEnableVertexAttribArray(positionLocation));
	glcheck(glBindBuffer(GL_ARRAY_BUFFER, m_pBuffer));
	glcheck(glVertexAttribPointer(positionLocation, 3, GL_FLOAT, GL_FALSE, 0, (void*)0));

	glcheck(glEnableVertexAttribArray(colorLocation));
	glcheck(glBindBuffer(GL_ARRAY_BUFFER, m_cBuffer));
	glcheck(glVertexAttribPointer(colorLocation, 4, GL_FLOAT, GL_FALSE, 0, (void*)0));

    //Draw triangles elements
    glcheck(glDrawArrays(GL_TRIANGLES,0, m_positions.size()));

    glcheck(glDisableVertexAttribArray(positionLocation));


    glcheck(glDisableVertexAttribArray(colorLocation));

}

void IndexCubeRenderable::do_draw()
{
	for (int i = 0 ; i < faces.size() ; i++) {
		rendertriangle(i);
	}
}

IndexCubeRenderable::~IndexCubeRenderable()
{
    glcheck(glDeleteBuffers(1, &m_pBuffer));
}
