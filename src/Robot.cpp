#include "Robot.hpp"

#include "Client.hpp"
#include "CommunicationService.hpp"
#include "Goal.hpp"
#include "Logger.hpp"
#include "MainApplication.hpp"
#include "MathUtils.hpp"
#include "Message.hpp"
#include "MessageTypes.hpp"
#include "RobotWorld.hpp"
#include "Server.hpp"
#include "Shape2DUtils.hpp"
#include "Wall.hpp"
#include "WayPoint.hpp"

#include <chrono>
#include <ctime>
#include <sstream>
#include <thread>

namespace Model
{
	/**
	 *
	 */
	Robot::Robot() : Robot("", wxDefaultPosition)
	{
	}
	/**
	 *
	 */
	Robot::Robot(const std::string &aName) : Robot(aName, wxDefaultPosition)
	{
	}
	/**
	 *
	 */
	Robot::Robot(const std::string &aName,
				 const wxPoint &aPosition) : name(aName),
											 size(wxDefaultSize),
											 position(aPosition),
											 front(0, 0),
											 speed(0.0),
											 acting(false),
											 driving(false),
											 communicating(false),
											 isStartButtonPressed(false),
											 isPathResponseReceived(false)
	{
		// We use the real position for starters, not an estimated position.
		startPosition = position;
	}
	/**
	 *
	 */
	Robot::~Robot()
	{
		if (driving)
		{
			Robot::stopDriving();
		}
		if (acting)
		{
			Robot::stopActing();
		}
		if (communicating)
		{
			stopCommunicating();
		}
	}
	/**
	 *
	 */
	void Robot::setName(const std::string &aName,
						bool aNotifyObservers /*= true*/)
	{
		name = aName;
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
	}
	/**
	 *
	 */
	wxSize Robot::getSize() const
	{
		return size;
	}
	/**
	 *
	 */
	void Robot::setSize(const wxSize &aSize,
						bool aNotifyObservers /*= true*/)
	{
		size = aSize;
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
	}
	/**
	 *
	 */
	void Robot::setPosition(const wxPoint &aPosition,
							bool aNotifyObservers /*= true*/)
	{
		position = aPosition;
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
	}
	/**
	 *
	 */
	BoundedVector Robot::getFront() const
	{
		return front;
	}
	/**
	 *
	 */
	void Robot::setFront(const BoundedVector &aVector,
						 bool aNotifyObservers /*= true*/)
	{
		front = aVector;
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
	}
	/**
	 *
	 */
	float Robot::getSpeed() const
	{
		return speed;
	}
	/**
	 *
	 */
	void Robot::setSpeed(float aNewSpeed,
						 bool aNotifyObservers /*= true*/)
	{
		speed = aNewSpeed;
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
	}
	/**
	 *
	 */
	void Robot::startActing()
	{
		acting = true;

		std::thread newRobotThread([this]
								   { startDriving(); });
		robotThread.swap(newRobotThread);
	}
	/**
	 *
	 */
	void Robot::startActing(int goalIndex)
	{
		acting = true;

		std::thread newRobotThread([this, goalIndex]
								   { startDriving(goalIndex); });
		robotThread.swap(newRobotThread);
	}
	/**
	 *
	 */
	void Robot::stopActing()
	{
		acting = false;
		driving = false;
		robotThread.join();
	}
	/**
	 *
	 */
	void Robot::startDriving()
	{
		driving = true;

		goal = RobotWorld::getRobotWorld().getGoal("Goal");
		calculateRoute(goal, false);

		//
		// Send route to client if this program has pressed startbutton
		if (!isStartButtonPressed)
		{

			// wait for client to respond with new path
			while (!isPathResponseReceived)
			{
				// wait for client to respond with new path
				std::this_thread::sleep_for(std::chrono::milliseconds(50)); // @suppress("Avoid magic numbers")
			}
			isPathResponseReceived = false;
		}
		else
		{
			isStartButtonPressed = false;

			// convert path to string
			std::string pathAsString = "";

			for (auto &vertex : path)
			{
				pathAsString += "[" + std::to_string(vertex.x) + "," + std::to_string(vertex.y) + "] ";
			}

			pathAsString += ";";

			std::string remoteIpAdres = "localhost";
			std::string remotePort = "12345";

			if (Application::MainApplication::isArgGiven("-remote_ip"))
			{
				remoteIpAdres = Application::MainApplication::getArg("-remote_ip").value;
			}
			if (Application::MainApplication::isArgGiven("-remote_port"))
			{
				remotePort = Application::MainApplication::getArg("-remote_port").value;
			}

			// log the ip and port
			Application::Logger::log(std::string("ip : " + remoteIpAdres + " port : " + remotePort).c_str());

			Messaging::Client c1ient(remoteIpAdres,
									 static_cast<unsigned short>(std::stoi(remotePort)), toPtr<Robot>());

			Messaging::Message message(Messaging::RobotPathRequest, pathAsString);
			c1ient.dispatchMessage(message);
		}
		//

		drive();
	}
	/**
	 *
	 */
	void Robot::startDriving(int goalIndex)
	{
		driving = true;

		// goal = RobotWorld::getRobotWorld().getGoal("Goal");
		std::vector<GoalPtr> goals = RobotWorld::getRobotWorld().getGoals();
		goal = goals[goalIndex];
		calculateRoute(goal, false);

		//
		// Send route to client if this program has pressed startbutton
		if (!isStartButtonPressed)
		{

			// wait for client to respond with new path
			while (!isPathResponseReceived)
			{
				// wait for client to respond with new path
				std::this_thread::sleep_for(std::chrono::milliseconds(50)); // @suppress("Avoid magic numbers")
			}
			isPathResponseReceived = false;
		}
		else
		{
			isStartButtonPressed = false;

			// convert path to string
			std::string pathAsString = "";

			for (auto &vertex : path)
			{
				pathAsString += "[" + std::to_string(vertex.x) + "," + std::to_string(vertex.y) + "] ";
			}

			pathAsString += ";";

			std::string remoteIpAdres = "localhost";
			std::string remotePort = "12345";

			if (Application::MainApplication::isArgGiven("-remote_ip"))
			{
				remoteIpAdres = Application::MainApplication::getArg("-remote_ip").value;
			}
			if (Application::MainApplication::isArgGiven("-remote_port"))
			{
				remotePort = Application::MainApplication::getArg("-remote_port").value;
			}

			// log the ip and port
			Application::Logger::log(std::string("ip : " + remoteIpAdres + " port : " + remotePort).c_str());

			Messaging::Client c1ient(remoteIpAdres,
									 static_cast<unsigned short>(std::stoi(remotePort)), toPtr<Robot>());

			Messaging::Message message(Messaging::RobotPathRequest, pathAsString);
			c1ient.dispatchMessage(message);
		}
		//

		drive();
	}
	/**
	 *
	 */
	void Robot::stopDriving()
	{
		driving = false;
	}
	/**
	 *
	 */
	void Robot::startCommunicating()
	{
		if (!communicating)
		{
			communicating = true;

			std::string localPort = "12345";
			if (Application::MainApplication::isArgGiven("-local_port"))
			{
				localPort = Application::MainApplication::getArg("-local_port").value;
			}

			if (Messaging::CommunicationService::getCommunicationService().isStopped())
			{
				TRACE_DEVELOP("Restarting the Communication service");
				Messaging::CommunicationService::getCommunicationService().restart();
			}

			server = std::make_shared<Messaging::Server>(static_cast<unsigned short>(std::stoi(localPort)),
														 toPtr<Robot>());
			Messaging::CommunicationService::getCommunicationService().registerServer(server);
		}
	}
	/**
	 *
	 */
	void Robot::stopCommunicating()
	{
		if (communicating)
		{
			communicating = false;

			std::string localPort = "12345";
			if (Application::MainApplication::isArgGiven("-local_port"))
			{
				localPort = Application::MainApplication::getArg("-local_port").value;
			}

			Messaging::Client c1ient("localhost",
									 static_cast<unsigned short>(std::stoi(localPort)),
									 toPtr<Robot>());
			Messaging::Message message(Messaging::StopCommunicatingRequest, "stop");
			c1ient.dispatchMessage(message);
		}
	}
	/**
	 *
	 */
	wxRegion Robot::getRegion(double enlargementFactor) const
	{
		wxPoint translatedPoints[] = {getFrontRight(enlargementFactor), getFrontLeft(enlargementFactor), getBackLeft(enlargementFactor / enlargementFactor), getBackRight(enlargementFactor / enlargementFactor)};
		return wxRegion(4, translatedPoints); // @suppress("Avoid magic numbers")
	}
	/**
	 *
	 */
	bool Robot::intersects(const wxRegion &aRegion, double enlargementFactor) const
	{
		wxRegion region = getRegion(enlargementFactor);
		region.Intersect(aRegion);
		return !region.IsEmpty();
	}
	/**
	 *
	 */
	wxPoint Robot::getFrontLeft(double enlargementFactor) const
	{
		int width = size.x;
		int enlargedLength = static_cast<int>(size.y * enlargementFactor);

		int x = position.x - (width / 2);
		int y = position.y - (enlargedLength / 2);

		int frontLeftX = x;
		int frontLeftY = y;

		double angle = Utils::Shape2DUtils::getAngle(front) + 0.5 * Utils::PI;
		double cosAngle = std::cos(angle);
		double sinAngle = std::sin(angle);

		int rotatedX = static_cast<int>((frontLeftX - position.x) * cosAngle - (frontLeftY - position.y) * sinAngle + position.x);
		int rotatedY = static_cast<int>((frontLeftX - position.x) * sinAngle + (frontLeftY - position.y) * cosAngle + position.y);

		return wxPoint(rotatedX, rotatedY);
	}
	/**
	 *
	 */
	wxPoint Robot::getFrontRight(double enlargementFactor) const
	{
		int width = size.x;
		int enlargedLength = static_cast<int>(size.y * enlargementFactor);

		int x = position.x - (width / 2);
		int y = position.y - (enlargedLength / 2);

		int frontRightX = x + width;
		int frontRightY = y;

		double angle = Utils::Shape2DUtils::getAngle(front) + 0.5 * Utils::PI;
		double cosAngle = std::cos(angle);
		double sinAngle = std::sin(angle);

		int rotatedX = static_cast<int>((frontRightX - position.x) * cosAngle - (frontRightY - position.y) * sinAngle + position.x);
		int rotatedY = static_cast<int>((frontRightX - position.x) * sinAngle + (frontRightY - position.y) * cosAngle + position.y);

		return wxPoint(rotatedX, rotatedY);
	}
	/**
	 *
	 */
	wxPoint Robot::getBackLeft(double enlargementFactor) const
	{
		int enlargedSizeX = static_cast<int>(size.x * enlargementFactor);
		int enlargedSizeY = static_cast<int>(size.y * enlargementFactor);

		int x = position.x - (enlargedSizeX / 2);
		int y = position.y - (enlargedSizeY / 2);

		wxPoint originalBackLeft(x, y + enlargedSizeY);
		double angle = Utils::Shape2DUtils::getAngle(front) + 0.5 * Utils::PI;

		wxPoint backLeft(
			static_cast<int>((originalBackLeft.x - position.x) * std::cos(angle) - (originalBackLeft.y - position.y) * std::sin(angle) + position.x),
			static_cast<int>((originalBackLeft.y - position.y) * std::cos(angle) + (originalBackLeft.x - position.x) * std::sin(angle) + position.y));

		return backLeft;
	}
	/**
	 *
	 */
	wxPoint Robot::getBackRight(double enlargementFactor) const
	{
		int enlargedSizeX = static_cast<int>(size.x * enlargementFactor);
		int enlargedSizeY = static_cast<int>(size.y * enlargementFactor);

		int x = position.x - (enlargedSizeX / 2);
		int y = position.y - (enlargedSizeY / 2);

		wxPoint originalBackRight(x + enlargedSizeX, y + enlargedSizeY);
		double angle = Utils::Shape2DUtils::getAngle(front) + 0.5 * Utils::PI;

		wxPoint backRight(
			static_cast<int>((originalBackRight.x - position.x) * std::cos(angle) - (originalBackRight.y - position.y) * std::sin(angle) + position.x),
			static_cast<int>((originalBackRight.y - position.y) * std::cos(angle) + (originalBackRight.x - position.x) * std::sin(angle) + position.y));

		return backRight;
	}
	/**
	 *
	 */
	void Robot::handleNotification()
	{
		//	std::unique_lock<std::recursive_mutex> lock(robotMutex);

		static int update = 0;
		if ((++update % 200) == 0) // @suppress("Avoid magic numbers")
		{
			notifyObservers();
		}
	}
	/**
	 *
	 */
	void Robot::handleRequest(Messaging::Message &aMessage)
	{
		FUNCTRACE_TEXT_DEVELOP(aMessage.asString());

		switch (aMessage.getMessageType())
		{
		case Messaging::StopCommunicatingRequest:
		{
			aMessage.setMessageType(Messaging::StopCommunicatingResponse);
			aMessage.setBody("StopCommunicatingResponse");
			// Handle the request. In the limited context of this works. I am not sure
			// whether this works OK in a real application because the handling is time sensitive,
			// i.e. 2 async timers are involved:
			// see CommunicationService::stopServer and Server::stopHandlingRequests
			Messaging::CommunicationService::getCommunicationService().stopServer(12345, true); // @suppress("Avoid magic numbers")

			break;
		}
		case Messaging::EchoRequest:
		{
			aMessage.setMessageType(Messaging::EchoResponse);
			aMessage.setBody("Messaging::EchoResponse: " + aMessage.asString());
			break;
		}
		case Messaging ::ClientWorldStateRequest:
		{
			// Extract the world data from the message body
			std::string receivedWorldData = aMessage.getBody();

			// get own world first to precent dupelication
			//  Prepare response with own world data
			aMessage.setMessageType(Messaging::ClientWorldStateResponse);
			aMessage.setBody(RobotWorld::getRobotWorld().getWorldAsString());

			// Update own world state with data from the other client
			Model::RobotWorld::getRobotWorld().setWorldFromString(receivedWorldData);

			Application::Logger::log("Processed ClientWorldStateRequest and sent world data back as response.");
			break;
		}
		case Messaging::MovedObjectRequest:
		{

			break;
		}
		case Messaging::RobotPathRequest:
		{

			break;
		}
		case Messaging::SleepRobotRequest:
		{
			RobotPtr vRobot = Model::RobotWorld::getRobotWorld().getRobot("vRobot");

			std::thread restartThread([vRobot]()
									  {
			vRobot->setSpeed(0.0, false);
			std::this_thread::sleep_for(std::chrono::milliseconds(8000));
			vRobot->setSpeed(10.0, false); });

			restartThread.detach();

			// // stop robot
			// if (vRobot->isActing())
			// {
			// 	Application::Logger::log("!!! Received SleepRobotRequest, stopping robot.");
			// 	// vRobot->setStartButtonPressed(false);
			// 	// vRobot->stopActing();
			// }
			// else
			// {
			// 	Application::Logger::log("!!! Received SleepRobotRequest, but robot is not acting.");
			// }

			// // send sleep request
			// std::string remoteIpAdres = "localhost";
			// std::string remotePort = "12345";

			// if (Application::MainApplication::isArgGiven("-remote_ip"))
			// {
			// 	remoteIpAdres = Application::MainApplication::getArg("-remote_ip").value;
			// }
			// if (Application::MainApplication::isArgGiven("-remote_port"))
			// {
			// 	remotePort = Application::MainApplication::getArg("-remote_port").value;
			// }

			// // log the ip and port
			// // Application::Logger::log(std::string("ip : " + remoteIpAdres + " port : " + remotePort).c_str());

			// Messaging::Client c1ient(remoteIpAdres,
			// 						 static_cast<unsigned short>(std::stoi(remotePort)), toPtr<Robot>());

			// Messaging::Message message(Messaging::SleepRobotResponse);

			// c1ient.dispatchMessage(message);
			// Application::Logger::log("!!! SEND SLEEP RESPONSE");

			// sleep timer
			// std::this_thread::sleep_for(std::chrono::milliseconds(5000)); // @suppress("Avoid magic numbers")

			//// start robot
			// vRobot->setStartButtonPressed(true);
			// vRobot->startActing(1);

			break;
		}
		case Messaging::StartRobotRequest:
		{

			const auto &robot = Model::RobotWorld::getRobotWorld().getRobot("Robot");
			const auto &goal = Model::RobotWorld::getRobotWorld().getGoal("Goal");
			short int goalIndex = 0;

			if (robot && !robot->isActing())
			{
				robot->setStartButtonPressed(true);
				robot->startActing(0);
			}
			else
			{
				Application::Logger::log("!!! Received StartRobotRequest, but robot is already acting.");
			}
			break;
		}
		case Messaging::StopRobotRequest:
		{
			// Stop the robot if it's acting
			// if (isActing())
			// {
			// 	setStartButtonPressed(false);
			// 	stopActing();
			// 	Application::Logger::log("!!! Received StopRobotRequest, stopping robot.");
			// }
			// else
			// {
			// 	Application::Logger::log("!!! Received StopRobotRequest, but robot is not acting.");
			// }
			// Optionally, send back an acknowledgment
			break;
		}
		case Messaging::UpdateRobotPositionRequest:
		{
			// Parse the position and orientation from the message body
			std::string body = aMessage.getBody();
			std::istringstream iss(body);
			std::string token;

			int values[4];
			int index = 0;
			while (std::getline(iss, token, ',') && index < 4)
			{
				values[index++] = std::stoi(token);
			}

			if (index == 4)
			{
				int x = values[0];
				int y = values[1];
				int frontX = values[2];
				int frontY = values[3];

				// Update the position and orientation of vRobot
				RobotPtr vRobot = Model::RobotWorld::getRobotWorld().getRobot("vRobot");
				if (vRobot)
				{
					vRobot->setPosition(wxPoint(x, y));
					vRobot->setFront(BoundedVector(frontX, frontY));
					Application::Logger::log("Updated vRobot position to (" + std::to_string(x) + ", " + std::to_string(y) + ")");
					Application::Logger::log("Updated vRobot orientation to (" + std::to_string(frontX) + ", " + std::to_string(frontY) + ")");
				}
				else
				{
					Application::Logger::log("vRobot not found in RobotWorld");
				}
			}
			else
			{
				Application::Logger::log("Invalid data format in UpdateRobotPositionRequest");
			}
			break;
		}
		default:
		{
			TRACE_DEVELOP(__PRETTY_FUNCTION__ + std::string(": default not implemented"));
			break;
		}
		}
	}
	/**
	 *
	 */
	void Robot::handleResponse(const Messaging::Message &aMessage)
	{
		FUNCTRACE_TEXT_DEVELOP(aMessage.asString());

		switch (aMessage.getMessageType())
		{
		case Messaging::StopCommunicatingResponse:
		{
			// Messaging::CommunicationService::getCommunicationService().stop();
			break;
		}
		case Messaging::EchoResponse:
		{
			break;
		}
		case Messaging::ClientWorldStateResponse:
		{
			std::string receivedWorldData = aMessage.getBody();

			// Update own world state with data from the other client
			Model::RobotWorld::getRobotWorld().setWorldFromString(receivedWorldData);

			Application::Logger::log("RESPONSE RECIEVED: World updated from ClientWorldStateResponse.");

			// Optionally, set isWorldSynchronized to true
			// isWorldSynchronized = true;

			break;
		}
		case Messaging::MovedObjectResponse:
		{
			break;
		}
		case Messaging::RobotPathResponse:
		{

			break;
		}
		case Messaging::DrivingStateResponse:
		{

			break;
		}
		case Messaging::SleepRobotResponse:
		{
			RobotPtr vRobot = Model::RobotWorld::getRobotWorld().getRobot("Robot");
			Application::Logger::log("!!! RECIEVED SLEEP RESPONSE");
			// // stop robot
			// if (vRobot->isActing())
			// {
			// 	// vRobot->setStartButtonPressed(false);
			// 	// vRobot->stopActing();
			// 	Application::Logger::log("!!! Received SleepRobotResponse, stopping vRobot.");
			// }
			// else
			// {
			// 	Application::Logger::log("!!! Received SleepRobotResponse, but vRobot is not acting.");
			// }

			// sleep timer
			// std::this_thread::sleep_for(std::chrono::milliseconds(5000)); // @suppress("Avoid magic numbers")

			// std::thread restartThread([vRobot]()
			// 						  {
			// 							vRobot->setSpeed(0.0, false);
			// std::this_thread::sleep_for(std::chrono::milliseconds(5000));
			// vRobot->setSpeed(10.0, false); });
			// restartThread.detach();

			// // start robot
			// vRobot->setStartButtonPressed(true);
			// vRobot->startActing(0);

			break;
		}
		default:
		{
			TRACE_DEVELOP(__PRETTY_FUNCTION__ + std::string(": default not implemented, ") + aMessage.asString());
			break;
		}
		}
	}
	/**
	 *
	 */
	std::string Robot::asString() const
	{
		std::ostringstream os;

		os << "Robot " << name << " at (" << position.x << "," << position.y << ")";

		return os.str();
	}
	/**
	 *
	 */
	std::string Robot::asDebugString() const
	{
		std::ostringstream os;

		os << "Robot:\n";
		os << "Robot " << name << " at (" << position.x << "," << position.y << ")\n";

		return os.str();
	}
	/**
	 *
	 */
	void Robot::drive()
	{
		bool evaded = false;
		int delayTime = 500;
		PathAlgorithm::Path currentPath = path;
		int evasionCounter = 0;
		try
		{
			// Initialize speed and starting position
			speed = static_cast<float>(Application::MainApplication::getSettings().getSpeed());
			double collisionDistance = 4.0;
			if (std::fabs(speed - 0.0) <= std::numeric_limits<float>::epsilon())
			{
				setSpeed(10.0, false);
			}
			startPosition = position;

			unsigned pathPoint = 0;
			while (position.x > 0 && position.x < 500 && position.y > 0 && position.y < 500)
			{
				// should only calc initual path
				//  Check if we've reached the end of the path or need to recalculate
				if (pathPoint >= path.size() || (collision()))
				{
					driving = false;

					// Recalculate the path considering current dynamic obstacles
					std::cout << "calculating goal 825" << std::endl;
					calculateRoute(goal, true);

					pathPoint = 0;

					if (path.empty())
					{
						// No path found, stop driving
						Application::Logger::log("No path found, stopping robot.");
						driving = false;
						break;
					}

					// while (path.empty() && pathPoint != 0)
					// {
					// 	// Update position along the path
					// 	pathPoint -= static_cast<unsigned int>(speed);
					// 	const PathAlgorithm::Vertex &vertex = path[pathPoint];
					// 	front = BoundedVector(vertex.asPoint(), position);
					// 	position.x = vertex.x;
					// 	position.y = vertex.y;
					// 	sendPositionUpdateOverNetwork();
					// 	// Sleep to simulate movement over time
					// 	std::this_thread::sleep_for(std::chrono::milliseconds(delayTime));
					// }

					// Reset pathPoint after recalculating
					driving = true;
				}

				if (pathPoint >= path.size() || (collision(collisionDistance)))
				{
					Application::Logger::log("EVESION DEPLOYED!");

					driving = false;

					// sleep timer
					// std::this_thread::sleep_for(std::chrono::milliseconds(5000)); // @suppress("Avoid magic numbers")

					std::cout << "calculating goal 846" << std::endl;
					calculateRoute(goal, true);

					// pathPoint = 0;

					if (pathPoint != 0 && (path.empty()))
					{
						path = currentPath;

						std::random_device rd;
						std::mt19937 gen(rd());
						std::uniform_int_distribution<> backtraceSteps(0, 15);
						int indexLimit = backtraceSteps(gen);

						driving = true;
						std::cout << "Drive backwards" << std::endl;
						for (int i = 0; i < indexLimit; ++i)
						{
							if (pathPoint != 0)
							{
								// Update position along the path
								pathPoint -= static_cast<unsigned int>(speed);
								const PathAlgorithm::Vertex &vertex = path[pathPoint];
								front = BoundedVector(vertex.asPoint(), position);
								position.x = vertex.x;
								position.y = vertex.y;
								sendPositionUpdateOverNetwork();
								// Sleep to simulate movement over time
								std::this_thread::sleep_for(std::chrono::milliseconds(delayTime));
							}
						}
						if (evasionCounter > 2)
						{
							std::cout << "evasion counter higher then 2, sleeping for 2 times delaytime" << std::endl;
							std::this_thread::sleep_for(std::chrono::milliseconds(delayTime * evasionCounter));
							if (evasionCounter > 3)
							{
								std::cout << "evasion counter higher then 4, reset counter" << std::endl;
								evasionCounter = 0;
							}

						}

						std::cout << "calculating goal 877" << std::endl;
						driving = false;
						calculateRoute(goal, true);

						pathPoint = 0;
						// driving = true;
					}
					else
					{
						std::cout << "set new path to current path" << std::endl;
						currentPath = path;
						pathPoint = 0;
					}

					if ((collisionDistance - 0.8) > 1.0)
					{
						collisionDistance -= 0.8;
						std::cout << "reduce collision range to: " << collisionDistance << std::endl;
					}
					else
					{
						collisionDistance = 1.1;
					}

					// //test waypoint evasion when no path found
					// while (path.empty())
					// {
					// 	driving = false;
					// 	// create random waypoint
					// 	std::random_device rd;
					// 	std::mt19937 gen(rd());
					// 	std::uniform_int_distribution<> disX(0, 500);
					// 	std::uniform_int_distribution<> disY(0, 500);

					// 	wxPoint location(disX(gen), disY(gen));
					// 	GoalPtr waypoint = std::make_shared<Goal>("Waypoint", location);

					// 	// go to waypoint
					// 	calculateRoute(waypoint, true);

					// 	pathPoint = 0;

					// 	// No path found, stop driving
					// 	Application::Logger::log("Cannot create evsion path, stopping robot.");
					// 	driving = true;
					// 	break;
					// }

					// legacy no path found
					if (path.empty())
					{
						// No path found, stop driving
						Application::Logger::log("Cannot create evsion path, stopping robot.");
						driving = false;
						break;
					}

					evaded = true;
					driving = true;
					std::cout << "end evasion loop" << std::endl;
				}

				// Update position along the path
				const PathAlgorithm::Vertex &vertex = path[pathPoint];
				front = BoundedVector(vertex.asPoint(), position);
				position.x = vertex.x;
				position.y = vertex.y;

				sendPositionUpdateOverNetwork();
				std::cout << "update position 946" << std::endl;

				// Move to the next point based on speed
				pathPoint += static_cast<unsigned int>(speed);
				if (pathPoint >= path.size())
				{
					pathPoint = path.size() - 1;
				}

				// Notify observers
				notifyObservers();

				// Sleep to simulate movement over time
				std::this_thread::sleep_for(std::chrono::milliseconds(delayTime));

				// Check if we've arrived at the goal
				if (arrived(goal))
				{
					std::cout << "arrived" << std::endl;
					Application::Logger::log("Arrived at the goal.");
					driving = false;
					break;
				}

				if (!driving)
				{
					std::cout << "not driving, STOP" << std::endl;
					break;
				}
			}
		}
		catch (std::exception &e)
		{
			std::cout << "error" << std::endl;
			Application::Logger::log(__PRETTY_FUNCTION__ + std::string(": ") + e.what());
		}
		catch (...)
		{
			std::cout << "error" << std::endl;
			Application::Logger::log(__PRETTY_FUNCTION__ + std::string(": unknown exception"));
		}
	}
	/**
	 *
	 */
	void Robot::calculateRoute(GoalPtr aGoal, bool evadeRobot)
	{
		if (evadeRobot)
		{
			path.clear();
			if (aGoal)
			{
				// PathAlgorithm::Path pathBackup = path;

				// Collect positions of other robots as dynamic obstacles
				std::vector<wxPoint> dynamicObstacles;

				const auto &robots = RobotWorld::getRobotWorld().getRobots();
				for (const auto &otherRobot : robots)
				{
					if (otherRobot->getObjectId() != getObjectId())
					{
						dynamicObstacles.push_back(otherRobot->getPosition());

						// const auto &otherPath = otherRobot->getPath();
						// for (const auto &vertex : otherPath)
						// {
						// 	dynamicObstacles.push_back(vertex.asPoint());
						// }
					}
				}

				// Turn off logging if not debugging AStar
				Application::Logger::setDisable();

				front = BoundedVector(aGoal->getPosition(), position);
				PathAlgorithm::Path newPath = astar.search(position, aGoal->getPosition(), size, dynamicObstacles);

				if (newPath.empty())
				{
					// No path found, stop driving
					Application::Logger::log("Cannot create new evsion path, keep last calculated path.");
					path = newPath;
					return;
				}
				else
				{
					path = newPath;
				}

				Application::Logger::setDisable(false);
			}
		}
		else
		{
			// old calcRoute Code
			path.clear();
			if (aGoal)
			{
				// Turn off logging if not debugging AStar
				Application::Logger::setDisable();

				front = BoundedVector(aGoal->getPosition(), position);
				// handleNotificationsFor( astar);
				path = astar.search(position, aGoal->getPosition(), size);
				// stopHandlingNotificationsFor( astar);

				Application::Logger::setDisable(false);
			}
		}
	}
	/**
	 *
	 */
	// void Robot::calculateRoute(GoalPtr aGoal, const std::vector<wxPoint> &dynamicObstacles)
	// {
	// 	path.clear();
	// 	if (aGoal)
	// 	{
	// 		// Collect positions of other robots as dynamic obstacles
	// 		std::vector<wxPoint> dynamicObstacles;

	// 		const auto &robots = RobotWorld::getRobotWorld().getRobots();
	// 		for (const auto &otherRobot : robots)
	// 		{
	// 			if (otherRobot->getObjectId() != getObjectId())
	// 			{
	// 				dynamicObstacles.push_back(otherRobot->getPosition());
	// 			}
	// 		}

	// 		// Turn off logging if not debugging AStar
	// 		Application::Logger::setDisable();

	// 		front = BoundedVector(aGoal->getPosition(), position);
	// 		path = astar.search(position, aGoal->getPosition(), size, dynamicObstacles);

	// 		Application::Logger::setDisable(false);
	// 	}

	// 	// old calcRoute Code
	// 	//  path.clear();
	// 	//  if (aGoal)
	// 	//  {
	// 	//  	// Turn off logging if not debugging AStar
	// 	//  	Application::Logger::setDisable();

	// 	// 	front = BoundedVector(aGoal->getPosition(), position);

	// 	// 	// Modify the pathfinding algorithm to accept dynamic obstacles
	// 	// 	path = astar.search(position, aGoal->getPosition(), size, dynamicObstacles);

	// 	// 	Application::Logger::setDisable(false);
	// 	// }
	// }
	/**
	 *
	 */
	bool Robot::arrived(GoalPtr aGoal)
	{
		if (aGoal && intersects(aGoal->getRegion()))
		{
			return true;
		}
		return false;
	}
	/**
	 *
	 */
	bool Robot::collision()
	{
		wxPoint frontLeft = getFrontLeft();
		wxPoint frontRight = getFrontRight();
		wxPoint backLeft = getBackLeft();
		wxPoint backRight = getBackRight();

		const std::vector<WallPtr> &walls = RobotWorld::getRobotWorld().getWalls();
		for (WallPtr wall : walls)
		{
			if (Utils::Shape2DUtils::intersect(frontLeft, frontRight, wall->getPoint1(), wall->getPoint2()) ||
				Utils::Shape2DUtils::intersect(frontLeft, backLeft, wall->getPoint1(), wall->getPoint2()) ||
				Utils::Shape2DUtils::intersect(frontRight, backRight, wall->getPoint1(), wall->getPoint2()))
			{
				return true;
			}
		}
		// const std::vector<RobotPtr> &robots = RobotWorld::getRobotWorld().getRobots();
		// for (RobotPtr robot : robots)
		// {
		// 	if (getObjectId() == robot->getObjectId())
		// 	{
		// 		continue;
		// 	}
		// 	if (intersects(robot->getRegion()))
		// 	{
		// 		return true;
		// 	}
		// }
		return false;
	}

	bool Robot::collision(double enlargementFactor)
	{
		// Calculate enlarged corners
		// wxPoint frontLeft = getFrontLeft(enlargementFactor);
		// wxPoint frontRight = getFrontRight(enlargementFactor);
		// wxPoint backLeft = getBackLeft(enlargementFactor);
		// wxPoint backRight = getBackRight(enlargementFactor);

		// Rest of the collision detection remains the same
		// Check for collisions with walls
		// const std::vector<WallPtr> &walls = RobotWorld::getRobotWorld().getWalls();
		// for (WallPtr wall : walls)
		// {
		// 	if (Utils::Shape2DUtils::intersect(frontLeft, frontRight, wall->getPoint1(), wall->getPoint2()) ||
		// 		Utils::Shape2DUtils::intersect(frontLeft, backLeft, wall->getPoint1(), wall->getPoint2()) ||
		// 		Utils::Shape2DUtils::intersect(frontRight, backRight, wall->getPoint1(), wall->getPoint2()))
		// 	{
		// 		return true;
		// 	}
		// }

		// Check for collisions with other robots
		const std::vector<RobotPtr> &robots = RobotWorld::getRobotWorld().getRobots();
		for (RobotPtr robot : robots)
		{
			if (getObjectId() == robot->getObjectId())
			{
				continue;
			}
			if (intersects(robot->getRegion(enlargementFactor), enlargementFactor))
			{
				return true;
			}
		}
		return false;
	}

	void Robot::sendPositionUpdateOverNetwork()
	{
		// Prepare the message body with position and orientation
		// Assuming 'front' is a BoundedVector with x and y components
		std::string messageBody = std::to_string(position.x) + "," + std::to_string(position.y) + ",";
		messageBody += std::to_string(front.getX()) + "," + std::to_string(front.getY());

		std::string remoteIpAddress = "localhost";
		std::string remotePort = "12345";

		if (Application::MainApplication::isArgGiven("-remote_ip"))
		{
			remoteIpAddress = Application::MainApplication::getArg("-remote_ip").value;
		}
		if (Application::MainApplication::isArgGiven("-remote_port"))
		{
			remotePort = Application::MainApplication::getArg("-remote_port").value;
		}

		// Create a client and dispatch the message
		try
		{
			Messaging::Client client(remoteIpAddress, static_cast<unsigned short>(std::stoi(remotePort)), toPtr<Robot>());
			Messaging::Message message(Messaging::UpdateRobotPositionRequest, messageBody);
			client.dispatchMessage(message);
		}
		catch (const std::exception &e)
		{
			Application::Logger::log("Failed to send position update: " + std::string(e.what()));
		}
	}

	bool Robot::getStartButtonPressed() const
	{
		return isStartButtonPressed;
	}

	bool Robot::getPathResponseReceived() const
	{
		return isPathResponseReceived;
	}

	void Robot::setStartButtonPressed(bool aStartButtonPressed)
	{
		isStartButtonPressed = aStartButtonPressed;
	}

	void Robot::setPathResponseReceived(bool aPathResponseReceived)
	{
		isPathResponseReceived = aPathResponseReceived;
	}

} // namespace Model
