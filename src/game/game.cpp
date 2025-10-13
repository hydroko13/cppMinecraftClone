#include "game.h"

Game::Game() : levelGen(1022), cam(glm::vec3(0.0f, 50.0f, -5.0f), 0.0f, 0.0f), resLoader("resources") {



	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);

	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	this->window = glfwCreateWindow(width, height, "C++ minecraft clone", NULL, NULL);







	if (window == NULL) {
		std::cerr << "glfw window failed to create\n";
		glfwTerminate();

	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "glad load gl failed\n";
		glfwTerminate();

	}



	glViewport(0, 0, width, height);




	proj = glm::perspective(glm::radians(80.0f), (float)width / (float)height, 0.1f, 100.0f);
	view = glm::mat4(1.0f);



	view = glm::translate(view, glm::vec3(0.0f, 0.0f, -5.0f));









	Shader fragment_shader(resLoader.resourcePath("shaders/shader_fragment.glsl"), SHADER_TYPE_FRAG);
	Shader vertex_shader(resLoader.resourcePath("shaders/shader_vertex.glsl"), SHADER_TYPE_VERT);



	fragment_shader.compile();
	vertex_shader.compile();


	shaderProgram = ShaderProgram(vertex_shader, fragment_shader);


	shaderProgram.link();








	vertex_shader.clean();
	fragment_shader.clean();

	shaderProgram.use();



	level = Level();











	blocksTexture = Texture(resLoader.resourcePath("textures/block_atlas.png").string().c_str());



	blocksTexture.bind();


	glfwSetWindowAttrib(window, GLFW_RESIZABLE, GLFW_FALSE);


	/*glfwSetWindowUserPointer(window, );
	glfwSetMouseButtonCallback(window, mouse_press_callback);*/



	shaderProgram.use();

	shaderProgram.setUniform_1i("tex", 0);




	glEnable(GL_CULL_FACE);

	glClearColor(0.1f, 0.5f, 0.6f, 1.0f);

	glEnable(GL_DEPTH_TEST);


	lastTime = 0.0f;


	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	



}

void Game::run() {
	while (!glfwWindowShouldClose(window)) {

		float now = glfwGetTime();
		dt = now - lastTime;
		lastTime = now;

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glActiveTexture(GL_TEXTURE0);
		blocksTexture.bind();

		shaderProgram.use();

		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
			cam.moveLocal(glm::vec3(0.0f, 0.0f, 4.0f) * dt);
		}

		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
			cam.moveLocal(glm::vec3(0.0f, 0.0f, -4.0f) * dt);
		}

		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
			cam.moveLocal(glm::vec3(-4.0f, 0.0f, 0.0f) * dt);
		}

		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
			cam.moveLocal(glm::vec3(4.0f, 0.0f, 0.00f) * dt);

		}


		if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
			cam.move(glm::vec3(0.00f, 4.0f, 0.0f) * dt);
		}

		if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
			cam.move(glm::vec3(0.00f, -4.0f, 0.0f) * dt);
		}

		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
			break;
		}



		glfwSetWindowUserPointer(window, this);
		glfwSetMouseButtonCallback(window, mouseClick);



		glm::fvec3 ray(cam.cameraPos);

		uint64_t oChunkPosPacked;
		glm::ivec2 oChunkPos;
		glm::ivec3 oBlockPos;
		uint64_t oNChunkPosPacked;
		glm::ivec2 oNChunkPos;
		glm::ivec3 oNBlockPos;
		bool foundBlock = false;
		

		bool retractRay = false;
		bool foundNeighbor = false;



		float dist = 0.0f;

		while (true) {

			if (retractRay) {
				ray -= cam.cameraForward * 0.02f;

			}
			else {
				ray += cam.cameraForward * 0.08f;
				dist += 0.08f;

			}
			if (dist > 5.0f) {
				break;
			}

			
			glm::ivec2 chunkPos((int)floorf(ray.x / 8.0f), (int)floorf(ray.z / 8.0f));
			glm::ivec3 blockPos((int)floorf(ray.x * 2), (int)floorf(ray.y * 2), (int)floorf(ray.z * 2));
			glm::ivec3 blockPosInChunk(blockPos.x - (chunkPos.x * 16), blockPos.y, blockPos.z - (chunkPos.y * 16));

			



			uint64_t packedPos = level.encodeChunkCoords(chunkPos.x, chunkPos.y);




			if (level.doesChunkExist(packedPos)) {
				std::unique_ptr<Chunk>& chunk = level.chunks.at(packedPos);




				if (chunk->blocks[blockPosInChunk.y][blockPosInChunk.x][blockPosInChunk.z] != -1) {
					if (!retractRay) {
						oChunkPosPacked = packedPos;
						oChunkPos = chunkPos;

						oBlockPos = blockPosInChunk;

						retractRay = true;

						foundBlock = true;
						
					}

					
				}
				else {
					if (retractRay) {
						oNChunkPosPacked = packedPos;
						oNChunkPos = chunkPos;

						oNBlockPos = blockPosInChunk;

						retractRay = false;
						foundNeighbor = true;


						break;
					}
				}

			}





		}

		
		if (foundBlock) {

			

			blockLookingAt = BlockPos(oChunkPos, oBlockPos);
			
		}
		else {
			blockLookingAt = BlockPos();
			
		}
		if (foundNeighbor) {
			blockLookingAtNeighbor = BlockPos(oNChunkPos, oNBlockPos);
		}
		else {
			blockLookingAtNeighbor = BlockPos();
		}
		


		int chunkOrgX = (int)cam.cameraPos.x / 8.0f;
		int chunkOrgY = (int)cam.cameraPos.z / 8.0f;
		std::uniform_int_distribution chunkDist(-4, 3);

		for (int i = 0; i < 10; i++) {
			glm::ivec2 chunkPos(chunkOrgX - chunkDist(levelGen.gameRng), chunkOrgY - chunkDist(levelGen.gameRng));



			if (!level.doesChunkExist(level.encodeChunkCoords(chunkPos.x, chunkPos.y))) {
				level.addChunk(chunkPos, levelGen);
				break;
			}




		}











		double oldmx = mx;
		double oldmy = my;



		glfwGetCursorPos(window, &mx, &my);


		float relX = (float)(mx - oldmx);
		float relY = (float)(my - oldmy);



		cam.rotate(relY * -dt * 5, relX * dt * 5);



		//cam.cameraPos.x += 20.0f * dt;




		shaderProgram.setUniform_mat4f("proj", proj);



		shaderProgram.setUniform_mat4f("view", cam.getView());


		level.draw(shaderProgram, glm::ivec2(chunkOrgX, chunkOrgY));




		//renderobj.draw(shaderProgram);


		glBindVertexArray(0);

		glfwSwapBuffers(window);



		glfwPollEvents();
	}

	shaderProgram.clean();

	


	glfwTerminate();



}

void Game::mouseClick(GLFWwindow* window, int button, int action, int mods) {
	Game* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
		
	if (button == GLFW_MOUSE_BUTTON_LEFT) {

		if (action == GLFW_PRESS) {
			if (!game->blockLookingAt.noBlockPos) {
				
				game->level.setBlock(game->blockLookingAt, -1);
			}
		}
		
		
	}

	if (button == GLFW_MOUSE_BUTTON_RIGHT) {

		if (action == GLFW_PRESS) {
			if (!game->blockLookingAtNeighbor.noBlockPos) {
				game->level.setBlock(game->blockLookingAtNeighbor, 1);
			}

		}


	}


	

	
	



}