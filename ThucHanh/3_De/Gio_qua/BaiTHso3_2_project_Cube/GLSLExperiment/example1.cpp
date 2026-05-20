//Chương trình vẽ 1 hình lập phương đơn vị theo mô hình lập trình OpenGL hiện đại

#include "Angel.h"  /* Angel.h là file tự phát triển (tác giả Prof. Angel), có chứa cả khai báo includes glew và freeglut*/


// remember to prototype
void generateGeometry( void );
void initGPUBuffers( void );
void shaderSetup( void );
void display( void );
void keyboard( unsigned char key, int x, int y );


typedef vec4 point4;
typedef vec4 color4;
using namespace std;

// Số các đỉnh của các tam giác
const int NumPoints = 36;

point4 points[NumPoints]; /* Danh sách các đỉnh của các tam giác cần vẽ*/
color4 colors[NumPoints]; /* Danh sách các màu tương ứng cho các đỉnh trên*/


point4 vertices[8]; /* Danh sách 8 đỉnh của hình lập phương*/
color4 vertex_colors[8]; /*Danh sách các màu tương ứng cho 8 đỉnh hình lập phương*/

GLuint model_loc, view_loc, projection_loc; /* Các vị trí của biến đồng nhất trong shader*/
GLuint program;
mat4 instance;

GLfloat radius = 1, theta = 0, phi = 0;
const GLfloat dr = 5.0 * DegreesToRadians;

GLfloat l = -1.0, r = 1.0;
GLfloat bottom = -1.0, top = 1.0;
GLfloat zNear = 0.5, zFar = 3.0;

void initCube()
{
	// Gán giá trị tọa độ vị trí cho các đỉnh của hình lập phương
	vertices[0] = point4(-0.5, -0.5, 0.5, 1.0);
	vertices[1] = point4(-0.5, 0.5, 0.5, 1.0);
	vertices[2] = point4(0.5, 0.5, 0.5, 1.0);
	vertices[3] = point4(0.5, -0.5, 0.5, 1.0);
	vertices[4] = point4(-0.5, -0.5, -0.5, 1.0);
	vertices[5] = point4(-0.5, 0.5, -0.5, 1.0);
	vertices[6] = point4(0.5, 0.5, -0.5, 1.0);
	vertices[7] = point4(0.5, -0.5, -0.5, 1.0);

	// Gán giá trị màu sắc cho các đỉnh của hình lập phương	
	vertex_colors[0] = color4(0.0, 0.0, 0.0, 1.0); // black
	vertex_colors[1] = color4(1.0, 0.0, 0.0, 1.0); // red
	vertex_colors[2] = color4(1.0, 1.0, 0.0, 1.0); // yellow
	vertex_colors[3] = color4(0.0, 1.0, 0.0, 1.0); // green
	vertex_colors[4] = color4(0.0, 0.0, 1.0, 1.0); // blue
	vertex_colors[5] = color4(1.0, 0.0, 1.0, 1.0); // magenta
	vertex_colors[6] = color4(1.0, 1.0, 1.0, 1.0); // white
	vertex_colors[7] = color4(0.0, 1.0, 1.0, 1.0); // cyan
}
int Index = 0;
void quad(int a, int b, int c, int d)  /*Tạo một mặt hình lập phương = 2 tam giác, gán màu cho mỗi đỉnh tương ứng trong mảng colors*/
{
	colors[Index] = vertex_colors[a]; points[Index] = vertices[a]; Index++;
	colors[Index] = vertex_colors[b]; points[Index] = vertices[b]; Index++;
	colors[Index] = vertex_colors[c]; points[Index] = vertices[c]; Index++;
	colors[Index] = vertex_colors[a]; points[Index] = vertices[a]; Index++;
	colors[Index] = vertex_colors[c]; points[Index] = vertices[c]; Index++;
	colors[Index] = vertex_colors[d]; points[Index] = vertices[d]; Index++;
}
void makeColorCube(void)  /* Sinh ra 12 tam giác: 36 đỉnh, 36 màu*/

{
	quad(1, 0, 3, 2);
	quad(2, 3, 7, 6);
	quad(3, 0, 4, 7);
	quad(6, 5, 1, 2);
	quad(4, 5, 6, 7);
	quad(5, 4, 0, 1);
}
void generateGeometry( void )
{
	initCube();
	makeColorCube();
}


void initGPUBuffers( void )
{
	// Tạo một VAO - vertex array object
	GLuint vao;
    glGenVertexArrays( 1, &vao );     
    glBindVertexArray( vao );

    // Tạo và khởi tạo một buffer object
    GLuint buffer;
    glGenBuffers( 1, &buffer );
    glBindBuffer( GL_ARRAY_BUFFER, buffer );
    glBufferData( GL_ARRAY_BUFFER, sizeof(points)+sizeof(colors), NULL, GL_STATIC_DRAW );

	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
	glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(colors), colors); 
	
}


void shaderSetup( void )
{
	// Nạp các shader và sử dụng chương trình shader
    program = InitShader( "vshader1.glsl", "fshader1.glsl" );   // hàm InitShader khai báo trong Angel.h
    glUseProgram( program );

    // Khởi tạo thuộc tính vị trí đỉnh từ vertex shader
    GLuint loc_vPosition = glGetAttribLocation( program, "vPosition" );
	glEnableVertexAttribArray( loc_vPosition );
    glVertexAttribPointer(loc_vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0) );

	GLuint loc_vColor = glGetAttribLocation(program, "vColor");
	glEnableVertexAttribArray(loc_vColor);
	glVertexAttribPointer(loc_vColor, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(sizeof(points)));
	model_loc = glGetUniformLocation(program, "model");
	view_loc = glGetUniformLocation(program, "view");
	projection_loc = glGetUniformLocation(program, "projection");
    glClearColor( 1.0, 1.0, 1.0, 1.0 );        /* Thiết lập màu trắng là màu xóa màn hình*/
}

// Thêm 2 biến toàn cục này ở trên cùng (dưới dòng GLuint program;)
GLfloat gioX = 0.0f;       // Tọa độ dịch chuyển giỏ quà sang trái/phải
GLfloat quaiAngle = 0.0f;  // Góc xoay của quai xách

void day_hop(mat4 base_matrix){
	instance = base_matrix * Translate(0.0f, 0.0f, 0.0f) * Scale(1.4f, 0.04f, 0.8f);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);
}

void vien_hop(mat4 base_matrix, float x, float y, float z, float sx, float sy, float sz){
	instance = base_matrix * Translate(x, y, z) * Scale(sx, sy, sz);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);
}

void quai_hop(mat4 base_matrix) {
	mat4 pivot = base_matrix * Translate(0, 0.42f, 0) * RotateX(quaiAngle);

	instance = pivot * Translate(0, 0.7, 0) * Scale(1.4f, 0.04f, 0.04f);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);

	instance = pivot * Translate(-0.68, 0.35, 0) * Scale(0.04, 0.7, 0.04);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);

	instance = pivot * Translate(0.68, 0.35, 0) * Scale(0.04, 0.7, 0.04);
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance);
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);
}

void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);
	point4 eye(-1.2, 1, 1.5, 1);
	point4 at(0.0, 0.0, 0.0, 1.0);
	vec4 up(0.0, 1.0, 0.0, 1.0);
	mat4 mv = LookAt(eye, at, up);
	glUniformMatrix4fv(view_loc, 1, GL_TRUE, mv);

	mat4 p = Frustum(l, r, bottom, top, zNear, zFar);
	glUniformMatrix4fv(projection_loc, 1, GL_TRUE, p);
	// RẤT QUAN TRỌNG: Bật kiểm tra chiều sâu để các mặt 3D không đè lộn xộn
	
	mat4 base_matrix = Translate(gioX, -0.3, 0);
	day_hop(base_matrix);
	vien_hop(base_matrix, 0, 0.22, 0.38, 1.4, 0.4, 0.04);
	vien_hop(base_matrix, 0, 0.22, -0.38, 1.4, 0.4, 0.04);
	vien_hop(base_matrix, -0.68, 0.22, 0, 0.04, 0.4, 0.72);
	vien_hop(base_matrix, 0.68, 0.22, 0, 0.04, 0.4, 0.72);
	quai_hop(base_matrix);
	glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
	switch (key) {
	case 033:			// Phím Escape
		exit(1);
		break;
	case 'l':			// Dịch chuyển giỏ quà sang phải
		gioX -= 0.1f;
		break;
	case 'r':			// Dịch chuyển giỏ quà sang phải
		gioX += 0.1f;
		break;
	case 't':	
		if (quaiAngle < 90.0f)		// Dịch chuyển giỏ quà sang phải
			quaiAngle += 10.0f;
		break;
	case 'T':			// Dịch chuyển giỏ quà sang phải
		if (quaiAngle > -90.0f)
			quaiAngle -= 10.0f;
		break;
	}
	glutPostRedisplay(); // Gọi lại hàm display để cập nhật hình ảnh sau khi bấm phím
}


void reshape(int width, int height)
{
	glViewport(0, 0, width, height);
}

int main( int argc, char **argv )
{
	// main function: program starts here

    glutInit( &argc, argv );                       
    glutInitDisplayMode( GLUT_DOUBLE|GLUT_RGBA);
    glutInitWindowSize( 720, 720 );                 
	glutInitWindowPosition(320,350);               
    glutCreateWindow( "gio" );            

   
	glewInit();										

    generateGeometry( );                          
    initGPUBuffers( );							   
    shaderSetup( );                               

    glutDisplayFunc( display );                   
    glutKeyboardFunc( keyboard );                  
	glutReshapeFunc(reshape);
	glutMainLoop();
    return 0;
}
