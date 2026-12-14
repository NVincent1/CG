#version 400

// TODO: use a material instead of hardcoded values
// currently set to some sand color
uniform vec3  m_ambient   = vec3(0.58, 0.34, 0.18);
uniform vec3  m_diffuse   = vec3(1, 1, 1);
uniform vec3  m_specular  = vec3(0.1, 0.1, 0.1);
uniform float m_shininess = 1;

//Structure definition for Material, DirectionalLight, PointLight and SpotLight
//Parameters are exactly the same as the corresponding C++ classes
//Refer to the C++ documentation for more information

struct DirectionalLight
{
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight
{
    vec3 position;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};

struct SpotLight
{
    vec3 position;
    vec3 spotDirection;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;

    float innerCutOff;
    float outerCutOff;
};

#define MAX_NR_DIRECTIONAL_LIGHTS 10
uniform int numberOfDirectionalLight = 0;
uniform DirectionalLight directionalLight[MAX_NR_DIRECTIONAL_LIGHTS];

#define MAX_NR_POINT_LIGHTS 10
uniform int numberOfPointLight = 0;
uniform PointLight pointLight[MAX_NR_POINT_LIGHTS];

#define MAX_NR_SPOT_LIGHTS 10
uniform int numberOfSpotLight = 0;
uniform SpotLight spotLight[MAX_NR_SPOT_LIGHTS];

in vec3 surfacePosition;
in vec4 fragmentColor;
in vec3 normal;
in vec3 cameraPosition;

in vec2 surfel_tcoord;

uniform sampler2D texSampler1;
uniform sampler2D texSampler2;

uniform float time;

out vec4 outColor;

vec4 angleDot(float dotprod, vec3 axis)
{
    float s = sqrt(0.5 - 0.5 * dotprod);
    float w = sqrt(0.5 + 0.5 * dotprod);
    return vec4(axis * s, w);
}

vec4 two_dirs_to_quat(vec3 v1, vec3 v2){
    vec3 axis = cross(v1, v2);
    float dotprod = dot(v1, v2);
    return angleDot(dotprod, axis);
}

vec4 qmul(vec4 q1, vec4 q2) {
	return vec4(
		q2.xyz * q1.w + q1.xyz * q2.w + cross(q1.xyz, q2.xyz),
		q1.w * q2.w - dot(q1.xyz, q2.xyz)
	);
}

vec3 rotate_vector(vec4 q, vec3 v) {
    vec4 qconj = q * vec4(-1, -1, -1, 1);
	return qmul(q, qmul(vec4(v, 0), qconj)).xyz;
}

//Phong illumination model for a directional light
vec3 computeDirectionalLight(DirectionalLight light, vec3 normal, vec3 surfel_to_camera)
{
    vec3 surfel_to_light = -light.direction;

    // Diffuse shading
    float diffuse_factor = max(dot(normal, surfel_to_light), 0.0);

    // Specular
    vec3 reflect_direction = reflect(-surfel_to_light, normal);
    float specular_dot = clamp(dot(surfel_to_camera, reflect_direction), 0, 1);
    float specular_factor = pow(specular_dot, m_shininess);

    // Combine results
    vec3 ambient  =                   light.ambient  * m_ambient ;
    vec3 diffuse  = diffuse_factor  * light.diffuse  * m_diffuse ;
    vec3 specular = specular_factor * light.specular * m_specular;

    return (ambient + diffuse + specular);
}

//Phong illumination model for a point light
vec3 computePointLight(PointLight light, vec3 normal, vec3 surfel_to_camera)
{
    // Diffuse shading
    vec3 surfel_to_light = light.position - surfacePosition;
    float distance = length( surfel_to_light );
    surfel_to_light *= float(1) / distance;
    float diffuse_factor = max(dot(normal, surfel_to_light), 0.0);
    
    // Specular
    vec3 reflect_direction = reflect(-surfel_to_light, normal);
    float specular_dot = clamp(dot(surfel_to_camera, reflect_direction), 0, 1);
    float specular_factor = pow(specular_dot, m_shininess);

    // Attenuation:
    float attenuation = 1/(light.constant + distance*light.linear + distance*distance*light.quadratic);

    // Combine results    
    vec3 ambient  = attenuation *                   light.ambient  * m_ambient ;
    vec3 diffuse  = attenuation * diffuse_factor  * light.diffuse  * m_diffuse ;
    vec3 specular = attenuation * specular_factor * light.specular * m_specular;

    return (ambient + diffuse + specular);
}

//Phong illumination model for a spot light
vec3 computeSpotLight(SpotLight light, vec3 normal, vec3 surfel_to_camera)
{
    // Diffuse
    vec3 surfel_to_light = light.position - surfacePosition;
    float distance = length( surfel_to_light );
    surfel_to_light *= float(1) / distance;
    float diffuse_factor = max(dot(normal, surfel_to_light), 0.0);
    
    // Specular
    vec3 reflect_direction = reflect(-surfel_to_light, normal);
    float specular_dot = clamp(dot(surfel_to_camera, reflect_direction), 0, 1);
    float specular_factor = pow(specular_dot, m_shininess);

    // Spotlight (soft edges): TODO
    float intensity = clamp((dot(surfel_to_light,-light.spotDirection)-light.outerCutOff)/(light.innerCutOff-light.outerCutOff),0,1);

    // Attenuation
    float attenuation = 1/(light.constant + distance*light.linear + distance*distance*light.quadratic);

    // Combine results    
    vec3 ambient  =             attenuation *                   light.ambient  * m_ambient ;
    vec3 diffuse  = intensity * attenuation * diffuse_factor  * light.diffuse  * m_diffuse ;
    vec3 specular = intensity * attenuation * specular_factor * light.specular * m_specular;
    
    return (ambient + diffuse + specular);
}

void main(){
    // Normal deviation weight
    float normal_weight = 5 ;

    //Surface to camera vector
    vec3 surfel_to_camera = normalize( cameraPosition - surfacePosition );

    int clampedNumberOfDirectionalLight = max(0, min(numberOfDirectionalLight, MAX_NR_DIRECTIONAL_LIGHTS));
    int clampedNumberOfPointLight = max(0, min(numberOfPointLight, MAX_NR_POINT_LIGHTS));
    int clampedNumberOfSpotLight = max(0, min(numberOfSpotLight, MAX_NR_SPOT_LIGHTS));

    // get the texel colors
    vec4 tex_sample = texture2D(texSampler1, surfel_tcoord);
    vec3 normal_sample = texture2D(texSampler2, surfel_tcoord).rgb;

    // normalize the normal (careful, the xy components should be positive and negative)
    normal_sample = normal_sample - vec3(0.5,0.5, 0);
    normal_sample.xy = normal_weight * normal_sample.xy;
    normal_sample = normalize(normal_sample);

    // Make a quaternion to remap this modified normal to our normal direction.
    // The blue color corresponds to untouched normal so we want the rotation that
    // make the z axis align to our surfel normal
    vec4 q = two_dirs_to_quat(vec3(0,0,1), normal);
    vec3 tilted_normal = rotate_vector(q, normal_sample);

    vec3 tmpColor = vec3(0.0, 0.0, 0.0);

    for(int i=0; i<clampedNumberOfDirectionalLight; ++i)
        tmpColor += computeDirectionalLight(directionalLight[i], tilted_normal, surfel_to_camera);

    for(int i=0; i<clampedNumberOfPointLight; ++i)
        tmpColor += computePointLight(pointLight[i], tilted_normal, surfel_to_camera);

    for(int i=0; i<clampedNumberOfSpotLight; ++i)
        tmpColor += computeSpotLight(spotLight[i], tilted_normal, surfel_to_camera);

    outColor = vec4(tmpColor * 2, 1.0) * tex_sample;
}
