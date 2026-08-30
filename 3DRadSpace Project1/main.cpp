#include <Engine3DRadSpace/Games/Game.hpp>
#include <Engine3DRadSpace/Objects/ObjectList.hpp>
#include <Engine3DRadSpace/Objects/Impl/Skinmesh.hpp>
#include <Engine3DRadSpace/Objects/Impl/FreeCam.hpp>
#include <Engine3DRadSpace/Objects/Impl/Skybox.hpp>
#include <Engine3DRadSpace/Physics/Objects/RigidStatic.hpp>
#include <Engine3DRadSpace/Physics/Objects/RigidDynamic.hpp>
#include <Engine3DRadSpace/Objects/Impl/Box.hpp>
#include <Engine3DRadSpace/Objects/Impl/Sphere.hpp>
#include <Engine3DRadSpace/Graphics/Rendering/RenderingManager.hpp>
#include <Engine3DRadSpace/Objects/Impl/TextPrint.hpp>
#include <Engine3DRadSpace/Physics/Objects/Joint.hpp>

using namespace Engine3DRadSpace::Math;
using namespace Engine3DRadSpace::Objects;
using namespace Engine3DRadSpace::Physics;
using namespace Engine3DRadSpace::Physics::Objects;

class MyGame : public Engine3DRadSpace::Game
{
	std::mt19937 _rng;
	size_t numObjects;
	TextPrint* textPrint;
	RigidDynamic* spinner;
	Box* blade;
public:
	MyGame() : Game("MyGame"),
		_rng(std::random_device()()),
		numObjects(0),
		textPrint(nullptr),
		spinner(nullptr)
	{
		auto fc = Objects->AddNew<FreeCam>();
		fc.first->MovementSpeed = 100.0f;
		fc.first->InvertX = false;
		fc.first->InvertY = false;
		fc.first->Enabled = fc.first->Visible = true;
		fc.first->Position = Vector3(0, 75, 75);

		Objects->AddNew<Skybox>("skybox", true, ".\\Data\\Skyboxes\\0.skybox");
		
		auto [unused_blender, blenderID] = Objects->AddNew<RigidStatic>("blender", true, false, ".\\Data\\Models\\blender.x");
		auto blender = Objects->AddNew<Skinmesh>("blender", true, ".\\Data\\Models\\blender.x").first;
		blender->Transparent = true;
		blender->HasShadows = true;
		
		textPrint = Objects->AddNew<TextPrint>(
			"text", 
			true, 
			std::filesystem::path(".\\Data\\Fonts\\Arial.ttf"),
			"Press SPACE to create a rock. Num rocks ",
			Vector2(0.25f, 0.05f),
			0.0f,
			1.0f,
			Colors::Red,
			0	
		).first;
		
		//RenderingManager->MainLight.LightDirection = Vector3(7.0f, -5.0f, 0.0f).Normalize();

		auto [spinner, spinnerID] = Objects->AddNew<RigidDynamic>();
		spinner->Position = Vector3(0.0f, 5.0f, 0.0f);
		spinner->SetMass(0.0f);
		//spinner->SetKinematic(true);

		blade = Objects->AddNew<Box>("blade", true, Vector3(-25.0f, 2.0f, 0.0f), Quaternion(), Vector3(50.0f, 1.0f, 1.0f), Colors::Blue).first;
		spinner->Children.Add(blade);

		this->spinner = spinner;

		auto joint = Objects->AddNew<Joint>().first;
		joint->SetActor0(ObjectID(blenderID));
		joint->SetActor1(ObjectID(spinnerID));
		joint->SetJointType(JointType::Spherical);
	}

	void CreateRock()
	{
		auto rock = Objects->AddNew<RigidDynamic>().first;

		rock->Teleport(Vector3( 
			(static_cast<int>(_rng()) % 30),
			100,
			(static_cast<int>(_rng()) % 30))
		);

		auto mesh = Objects->AddNew<Skinmesh>("rock", true, ".\\Data\\Models\\Rock8\\rock08_mesh.x").first;
		auto collider = Objects->AddNew<Sphere>().first;
		collider->Visible = true;
		collider->Radius = 0.8f;

		rock->Children.Add(mesh);
		rock->Children.Add(collider);
		rock->ValidateChildren();

		++numObjects;

		textPrint->Text = "Press SPACE to create a rock. Num rocks " + std::to_string(numObjects) + " dt " + std::to_string(Draw_dt) + "FPS " + std::to_string(1.0f / Draw_dt);
	}

	void Draw3D() override
	{
		Game::Draw3D();
	}

	bool lastKeySet = false;

	void Initialize() override
	{
		Game::Initialize();
		blade->Visible = true;
	}

	void Update()
	{
		Game::Update();

		if (Keyboard.IsKeyDown(Engine3DRadSpace::Input::Key::Space))
		{
			if (!lastKeySet)
			{
				CreateRock();
				lastKeySet = true;
			}
		}
		else
		{
			lastKeySet = false;
		}

		spinner->SetAngularVelocity(Vector3(0.0f, 1.0f, 0.0f) * 10.0f);
		spinner->Teleport(Vector3::UnitY() * 0.75f, {});
	}

	~MyGame() override = default;
};

int main()
{
	MyGame game;
	game.Run();
}