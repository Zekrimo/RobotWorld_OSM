#include "RobotWorld.hpp"

#include "Goal.hpp"
#include "Logger.hpp"
#include "Robot.hpp"
#include "Wall.hpp"
#include "WayPoint.hpp"

#include <algorithm>

namespace Model
{
	/**
	 *
	 */
	/* static */ RobotWorld &RobotWorld::RobotWorld::getRobotWorld()
	{
		static RobotWorld robotWorld;
		return robotWorld;
	}
	/**
	 *
	 */
	RobotPtr RobotWorld::newRobot(const std::string &aName /*= "New Robot"*/,
								  const wxPoint &aPosition /*= wxPoint(-1,-1)*/,
								  bool aNotifyObservers /*= true*/)
	{
		RobotPtr robot = std::make_shared<Robot>(aName, aPosition);
		robots.push_back(robot);
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
		return robot;
	}
	/**
	 *
	 */
	WayPointPtr RobotWorld::newWayPoint(const std::string &aName /*= "new WayPoint"*/,
										const wxPoint &aPosition /*= wxPoint(-1,-1)*/,
										bool aNotifyObservers /*= true*/)
	{
		WayPointPtr wayPoint(new WayPoint(aName, aPosition));
		wayPoints.push_back(wayPoint);
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
		return wayPoint;
	}
	/**
	 *
	 */
	GoalPtr RobotWorld::newGoal(const std::string &aName /*= "New Goal"*/,
								const wxPoint &aPosition /*= wxPoint(-1,-1)*/,
								bool aNotifyObservers /*= true*/)
	{
		GoalPtr goal = std::make_shared<Goal>(aName, aPosition);
		goals.push_back(goal);
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
		return goal;
	}
	/**
	 *
	 */
	WallPtr RobotWorld::newWall(const wxPoint &aPoint1,
								const wxPoint &aPoint2,
								bool aNotifyObservers /*= true*/)
	{
		WallPtr wall = std::make_shared<Wall>(aPoint1, aPoint2);
		walls.push_back(wall);
		if (aNotifyObservers == true)
		{
			notifyObservers();
		}
		return wall;
	}
	/**
	 *
	 */
	void RobotWorld::deleteRobot(RobotPtr aRobot,
								 bool aNotifyObservers /*= true*/)
	{
		auto i = std::find_if(robots.begin(), robots.end(), [aRobot](RobotPtr r)
							  { return aRobot->getName() == r->getName(); });
		if (i != robots.end())
		{
			robots.erase(i);
			if (aNotifyObservers == true)
			{
				notifyObservers();
			}
		}
	}
	/**
	 *
	 */
	void RobotWorld::deleteWayPoint(WayPointPtr aWayPoint,
									bool aNotifyObservers /*= true*/)
	{
		auto i = std::find_if(wayPoints.begin(), wayPoints.end(), [aWayPoint](WayPointPtr w)
							  { return aWayPoint->getName() == w->getName(); });
		if (i != wayPoints.end())
		{
			wayPoints.erase(i);
			if (aNotifyObservers == true)
			{
				notifyObservers();
			}
		}
	}
	/**
	 *
	 */
	void RobotWorld::deleteGoal(GoalPtr aGoal,
								bool aNotifyObservers /*= true*/)
	{
		auto i = std::find_if(goals.begin(), goals.end(), [aGoal](GoalPtr g)
							  { return aGoal->getName() == g->getName(); });
		if (i != goals.end())
		{
			goals.erase(i);

			if (aNotifyObservers == true)
			{
				notifyObservers();
			}
		}
	}
	/**
	 *
	 */
	void RobotWorld::deleteWall(WallPtr aWall,
								bool aNotifyObservers /*= true*/)
	{
		auto i = std::find_if(walls.begin(), walls.end(), [aWall](WallPtr w)
							  { return aWall->getPoint1() == w->getPoint1() &&
									   aWall->getPoint2() == w->getPoint2(); });
		if (i != walls.end())
		{
			walls.erase(i);

			if (aNotifyObservers == true)
			{
				notifyObservers();
			}
		}
	}
	/**
	 *
	 */
	RobotPtr RobotWorld::getRobot(const std::string &aName) const
	{
		if (auto i = std::find_if(robots.begin(), robots.end(), [&aName](RobotPtr robot)
								  { return robot->getName() == aName; });
			i != robots.end())
		{
			return *i;
		}
		return nullptr;
	}
	/**
	 *
	 */
	RobotPtr RobotWorld::getRobot(const Base::ObjectId &anObjectId) const
	{
		if (auto i = std::find_if(robots.begin(), robots.end(), [&anObjectId](RobotPtr robot)
								  { return robot->getObjectId() == anObjectId; });
			i != robots.end())
		{
			return *i;
		}
		return nullptr;
	}
	/**
	 *
	 */
	WayPointPtr RobotWorld::getWayPoint(const std::string &aName) const
	{
		if (auto i = std::find_if(wayPoints.begin(), wayPoints.end(), [&aName](WayPointPtr wayPoint)
								  { return wayPoint->getName() == aName; });
			i != wayPoints.end())
		{
			return *i;
		}
		return nullptr;
	}
	/**
	 *
	 */
	WayPointPtr RobotWorld::getWayPoint(const Base::ObjectId &anObjectId) const
	{
		if (auto i = std::find_if(wayPoints.begin(), wayPoints.end(), [&anObjectId](WayPointPtr wayPoint)
								  { return wayPoint->getObjectId() == anObjectId; });
			i != wayPoints.end())
		{
			return *i;
		}
		return nullptr;
	}
	/**
	 *
	 */
	GoalPtr RobotWorld::getGoal(const std::string &aName) const
	{
		if (auto i = std::find_if(goals.begin(), goals.end(), [&aName](GoalPtr goal)
								  { return goal->getName() == aName; });
			i != goals.end())
		{
			return *i;
		}
		return nullptr;
	}
	/**
	 *
	 */
	GoalPtr RobotWorld::getGoal(const Base::ObjectId &anObjectId) const
	{
		if (auto i = std::find_if(goals.begin(), goals.end(), [&anObjectId](GoalPtr goal)
								  { return goal->getObjectId() == anObjectId; });
			i != goals.end())
		{
			return *i;
		}
		return nullptr;
	}
	/**
	 *
	 */
	WallPtr RobotWorld::getWall(const Base::ObjectId &anObjectId) const
	{
		if (auto i = std::find_if(walls.begin(), walls.end(), [&anObjectId](WallPtr wall)
								  { return wall->getObjectId() == anObjectId; });
			i != walls.end())
		{
			return *i;
		}
		return nullptr;
	}

	/**
	 *
	 */
	const std::vector<RobotPtr> &RobotWorld::getRobots() const
	{
		return robots;
	}
	/**
	 *
	 */
	const std::vector<WayPointPtr> &RobotWorld::getWayPoints() const
	{
		return wayPoints;
	}
	/**
	 *
	 */
	const std::vector<GoalPtr> &RobotWorld::getGoals() const
	{
		return goals;
	}
	/**
	 *
	 */
	const std::vector<WallPtr> &RobotWorld::getWalls() const
	{
		return walls;
	}
	/**
	 *
	 */
	void RobotWorld::populate(int UNUSEDPARAM(aNumberOfWalls))
	{
		RobotWorld::getRobotWorld().newRobot("Robot", wxPoint(56, 56), false); // @suppress("Avoid magic numbers")

		//		static const wxPoint coordinates[] = {
		//			wxPoint( 100, 25), wxPoint( 700, 25),
		//			wxPoint( 75, 200), wxPoint( 250, 600),
		//			wxPoint( 800, 300), wxPoint( 800, 700),
		//			wxPoint( 50, 825), wxPoint( 600, 825)};
		//
		//		for (int i = 0; i < 2 * aNumberOfWalls; i += 2)
		//		{
		//			RobotWorld::getRobotWorld().newWall( coordinates[i], coordinates[i + 1],false);
		//		}
		//
		//		RobotWorld::getRobotWorld().newGoal( "Goal", wxPoint(850, 500),false); // @suppress("Avoid magic numbers")

		// world boundaries
		RobotWorld::getRobotWorld().newWall(wxPoint(0, 0), wxPoint(0, 512), false);
		RobotWorld::getRobotWorld().newWall(wxPoint(0, 0), wxPoint(512, 0), false);
		RobotWorld::getRobotWorld().newWall(wxPoint(512, 0), wxPoint(512, 512), false);
		RobotWorld::getRobotWorld().newWall(wxPoint(0, 512), wxPoint(512, 512), false);

		// // obstacles
		// RobotWorld::getRobotWorld().newWall(wxPoint(0, 112), wxPoint(312, 112), false);	  // @suppress("Avoid magic numbers")
		// RobotWorld::getRobotWorld().newWall(wxPoint(512, 400), wxPoint(200, 400), false); // @suppress("Avoid magic numbers")

		RobotWorld::getRobotWorld().newGoal("Goal", wxPoint(456, 456), false); // @suppress("Avoid magic numbers")

		notifyObservers();
	}
	/**
	 *
	 */
	void RobotWorld::unpopulate(bool aNotifyObservers /*= true*/)
	{
		for (auto robot : robots)
		{
			if (robot->isCommunicating())
			{
				robot->stopCommunicating();
			}
		}
		robots.clear();
		wayPoints.clear();
		goals.clear();
		walls.clear();

		if (aNotifyObservers)
		{
			notifyObservers();
		}
	}
	/**
	 *
	 */
	void RobotWorld::unpopulate(const std::vector<Base::ObjectId> &aKeepObjects,
								bool aNotifyObservers /*= true*/)
	{
		if (robots.size() > 0)
		{
			robots.erase(std::remove_if(robots.begin(),
										robots.end(),
										[&aKeepObjects](RobotPtr aRobot)
										{
											return std::find(aKeepObjects.begin(),
															 aKeepObjects.end(),
															 aRobot->getObjectId()) == aKeepObjects.end();
										}),
						 robots.end());
		}
		if (wayPoints.size() > 0)
		{
			wayPoints.erase(std::remove_if(wayPoints.begin(),
										   wayPoints.end(),
										   [&aKeepObjects](WayPointPtr aWayPoint)
										   {
											   return std::find(aKeepObjects.begin(),
																aKeepObjects.end(),
																aWayPoint->getObjectId()) == aKeepObjects.end();
										   }),
							wayPoints.end());
		}
		if (goals.size() > 0)
		{
			goals.erase(std::remove_if(goals.begin(),
									   goals.end(),
									   [&aKeepObjects](GoalPtr aGoal)
									   {
										   return std::find(aKeepObjects.begin(),
															aKeepObjects.end(),
															aGoal->getObjectId()) == aKeepObjects.end();
									   }),
						goals.end());
		}
		if (walls.size() > 0)
		{
			walls.erase(std::remove_if(walls.begin(),
									   walls.end(),
									   [&aKeepObjects](WallPtr aWall)
									   {
										   return std::find(aKeepObjects.begin(),
															aKeepObjects.end(),
															aWall->getObjectId()) == aKeepObjects.end();
									   }),
						walls.end());
		}

		if (aNotifyObservers)
		{
			notifyObservers();
		}
	}

	std::string RobotWorld::getWorldAsString()
	{
		std::ostringstream os;
		os << "\n\n";

		// Helper lambda to serialize items without adding extra newlines or spaces
		auto serializeItems = [&os](const std::string &header, const auto &items, const auto &formatter)
		{
			os << header << "(";
			for (const auto &item : items)
			{
				os << formatter(item) << "\n";
			}
			os << ");\n";
		};

		// Formatter lambdas for each object type
		auto robotFormatter = [](const RobotPtr &ptr)
		{
			std::ostringstream oss;
			oss << "robot( \"" << ptr->getName()
				<< "\", pos(" << ptr->getPosition().x << "," << ptr->getPosition().y << "))";
			return oss.str();
		};

		auto wallFormatter = [](const WallPtr &ptr)
		{
			std::ostringstream oss;
			oss << "wall( "
				<< "pos(" << ptr->getPoint1().x << "," << ptr->getPoint1().y << "),"
				<< "pos(" << ptr->getPoint2().x << "," << ptr->getPoint2().y << "))";
			return oss.str();
		};

		auto waypointFormatter = [](const WayPointPtr &ptr)
		{
			std::ostringstream oss;
			oss << "waypoint( \"" << ptr->getName()
				<< "\", pos(" << ptr->getPosition().x << "," << ptr->getPosition().y << "))";
			return oss.str();
		};

		auto goalFormatter = [](const GoalPtr &ptr)
		{
			std::ostringstream oss;
			oss << "goal( \"" << ptr->getName()
				<< "\", pos(" << ptr->getPosition().x << "," << ptr->getPosition().y << "))";
			return oss.str();
		};

		// Serialize each type of object
		serializeItems("ROBOTS", robots, robotFormatter);
		serializeItems("WALLS", walls, wallFormatter);
		serializeItems("WAYPOINTS", wayPoints, waypointFormatter);
		serializeItems("GOALS", goals, goalFormatter);

		os << "\n\n";
		return os.str();
	}

	void RobotWorld::setWorldFromString(std::string aSharedWorldString)
	{
		auto message = aSharedWorldString;
		std::cout << "trying to build world from tcp..." << std::endl;
		Application::Logger::log("Building world from TCP request...");
		Application::Logger::log("Received world string: " + aSharedWorldString);

		// Extract sections for robots, walls, waypoints, and goals
		short robotDelimiterPositionStart = message.find("ROBOTS(");
		short robotDelimiterPositionEnd = message.find(");", robotDelimiterPositionStart);
		auto robotPositionString = message.substr(robotDelimiterPositionStart, robotDelimiterPositionEnd - robotDelimiterPositionStart);

		short wallDelimiterPositionStart = message.find("WALLS(");
		short wallDelimiterPositionEnd = message.find(");", wallDelimiterPositionStart);
		auto wallPositionString = message.substr(wallDelimiterPositionStart, wallDelimiterPositionEnd - wallDelimiterPositionStart);

		short waypointDelimiterPositionStart = message.find("WAYPOINTS(");
		short waypointDelimiterPositionEnd = message.find(");", waypointDelimiterPositionStart);
		auto waypointPositionString = message.substr(waypointDelimiterPositionStart, waypointDelimiterPositionEnd - waypointDelimiterPositionStart);

		short goalDelimiterPositionStart = message.find("GOALS(");
		short goalDelimiterPositionEnd = message.find(");", goalDelimiterPositionStart);
		auto goalPositionString = message.substr(goalDelimiterPositionStart, goalDelimiterPositionEnd - goalDelimiterPositionStart);

		// Parse walls
		while (wallPositionString.find("wall(") != std::string::npos)
		{
			std::string wallPos1 = wallPositionString.substr(wallPositionString.find("pos("), wallPositionString.find("),") - wallPositionString.find("pos(") + 1);
			std::string wallPosX1 = wallPos1.substr(wallPos1.find("(") + 1, wallPos1.find(",") - wallPos1.find("(") - 1);
			std::string wallPosY1 = wallPos1.substr(wallPos1.find(",") + 1, wallPos1.find(")") - wallPos1.find(",") - 1);

			wallPositionString.erase(0, wallPositionString.find("),") + 2);

			std::string wallPos2 = wallPositionString.substr(wallPositionString.find("pos("), wallPositionString.find("))") - wallPositionString.find("pos(") + 1);
			std::string wallPosX2 = wallPos2.substr(wallPos2.find("(") + 1, wallPos2.find(",") - wallPos2.find("(") - 1);
			std::string wallPosY2 = wallPos2.substr(wallPos2.find(",") + 1, wallPos2.find(")") - wallPos2.find(",") - 1);

			wallPositionString.erase(0, wallPositionString.find(")\n") + 2);

			wxPoint wallPosition1(std::stoi(wallPosX1), std::stoi(wallPosY1));
			wxPoint wallPosition2(std::stoi(wallPosX2), std::stoi(wallPosY2));
			if (RobotWorld::getRobotWorld().newWall(wallPosition1, wallPosition2, true))
			{
				std::cout << "wall at: '" << wallPosition1.x << "' , '" << wallPosition1.y << "' and '" << wallPosition2.x << "' , '" << wallPosition2.y << "'" << std::endl;
			}
		}

		// Parse waypoints
		while (waypointPositionString.find("waypoint(") != std::string::npos)
		{
			std::string waypointPos = waypointPositionString.substr(waypointPositionString.find("pos("), waypointPositionString.find("))") - waypointPositionString.find("pos(") + 1);
			std::string waypointPosX = waypointPos.substr(waypointPos.find("(") + 1, waypointPos.find(",") - waypointPos.find("(") - 1);
			std::string waypointPosY = waypointPos.substr(waypointPos.find(",") + 1, waypointPos.find(")") - waypointPos.find(",") - 1);

			short nameDelimiterPositionStart = waypointPositionString.find("waypoint(") + 10;
			short nameDelimiterPositionEnd = waypointPositionString.find("\",", nameDelimiterPositionStart);
			auto name = waypointPositionString.substr(nameDelimiterPositionStart, nameDelimiterPositionEnd - nameDelimiterPositionStart);
			waypointPositionString.erase(0, waypointPositionString.find(")\n") + 2);

			wxPoint waypointPosition(std::stoi(waypointPosX), std::stoi(waypointPosY));
			if (RobotWorld::getRobotWorld().newWayPoint(name, waypointPosition, true))
			{

				std::cout << "waypoint at: '" << waypointPosition.x << "' , '" << waypointPosition.y << "'" << std::endl;
			}
		}

		// Parse goals
		while (goalPositionString.find("goal(") != std::string::npos)
		{
			std::string goalPos = goalPositionString.substr(goalPositionString.find("pos("), goalPositionString.find("))") - goalPositionString.find("pos(") + 1);
			std::string goalPosX = goalPos.substr(goalPos.find("(") + 1, goalPos.find(",") - goalPos.find("(") - 1);
			std::string goalPosY = goalPos.substr(goalPos.find(",") + 1, goalPos.find(")") - goalPos.find(",") - 1);

			short nameDelimiterPositionStart = goalPositionString.find("goal(") + 6;
			short nameDelimiterPositionEnd = goalPositionString.find("\",", nameDelimiterPositionStart);
			//auto name = goalPositionString.substr(nameDelimiterPositionStart, nameDelimiterPositionEnd - nameDelimiterPositionStart);
			auto name = "vGoal";
			goalPositionString.erase(0, goalPositionString.find(")\n") + 2);

			wxPoint goalPosition(std::stoi(goalPosX), std::stoi(goalPosY));

			// if (std::any_of(goals.begin(), goals.end(), [&goalPosition](GoalPtr goal)
			// 				{ return goal->getPosition() == goalPosition; }))
			// {
			// 	std::cout << "A goal already exists at position: " << goalPosition.x << ", " << goalPosition.y << std::endl;
			// 	return;
			// }

			if (RobotWorld::getRobotWorld().newGoal(name, goalPosition, true))
			{

				std::cout << "goal at: " << goalPosition.x << ", " << goalPosition.y << std::endl;
			}
		}

		// Parse robots
		while (robotPositionString.find("robot(") != std::string::npos)
		{
			std::string robotPos = robotPositionString.substr(robotPositionString.find("pos("), robotPositionString.find("))") - robotPositionString.find("pos(") + 1);
			std::string robotPosX = robotPos.substr(robotPos.find("(") + 1, robotPos.find(",") - robotPos.find("(") - 1);
			std::string robotPosY = robotPos.substr(robotPos.find(",") + 1, robotPos.find(")") - robotPos.find(",") - 1);

			short nameDelimiterPositionStart = robotPositionString.find("robot(") + 7;
			short nameDelimiterPositionEnd = robotPositionString.find("\",", nameDelimiterPositionStart);
			//auto name = robotPositionString.substr(nameDelimiterPositionStart, nameDelimiterPositionEnd - nameDelimiterPositionStart);
			auto name = "vRobot";
			robotPositionString.erase(0, robotPositionString.find(")\n") + 2);

			wxPoint robotPosition(std::stoi(robotPosX), std::stoi(robotPosY));

			// if (std::any_of(robots.begin(), robots.end(), [&robotPosition](RobotPtr robot)
			// 				{ return robot->getPosition() != robotPosition; }))
			// {
			// 	std::cout << "A robot already exists at position: " << robotPosition.x << ", " << robotPosition.y << std::endl;
				
			// }
			
			if (RobotWorld::getRobotWorld().newRobot(name, robotPosition, true))
			{

				std::cout << "robot at: '" << robotPosition.x << "' , '" << robotPosition.y << "'" << std::endl;
			}
			else 
			{

			}
		}
	}

	std::string RobotWorld::asCode() const
	{
		std::ostringstream os;
		os << "\n\n";
		for (RobotPtr ptr : robots)
		{
			os << "RobotWorld::getRobotWorld().newRobot( \"" << ptr->getName()
			   << "\", wxPoint(" << ptr->getPosition().x << "," << ptr->getPosition().y << "),false);\n";
		}
		for (WallPtr ptr : walls)
		{
			os << "RobotWorld::getRobotWorld().newWall( "
			   << "wxPoint(" << ptr->getPoint1().x << "," << ptr->getPoint1().y << "),"
			   << "wxPoint(" << ptr->getPoint2().x << "," << ptr->getPoint2().y << "),false);\n";
		}
		for (WayPointPtr ptr : wayPoints)
		{
			os << "RobotWorld::getRobotWorld().newWayPoint( \"" << ptr->getName()
			   << "\", wxPoint(" << ptr->getPosition().x << "," << ptr->getPosition().y << "),false);\n";
		}
		for (GoalPtr ptr : goals)
		{
			os << "RobotWorld::getRobotWorld().newGoal( \"" << ptr->getName()
			   << "\", wxPoint(" << ptr->getPosition().x << "," << ptr->getPosition().y << "),false);\n";
		}
		os << "\n\n";
		return os.str();
	}
	/**
	 *
	 */
	std::string RobotWorld::asString() const
	{
		return ModelObject::asString();
	}
	/**
	 *
	 */
	std::string RobotWorld::asDebugString() const
	{
		std::ostringstream os;

		os << asString() << '\n';

		for (RobotPtr ptr : robots)
		{
			os << ptr->asDebugString() << '\n';
		}
		for (WayPointPtr ptr : wayPoints)
		{
			os << ptr->asDebugString() << '\n';
		}
		for (GoalPtr ptr : goals)
		{
			os << ptr->asDebugString() << '\n';
		}
		for (WallPtr ptr : walls)
		{
			os << ptr->asDebugString() << '\n';
		}

		return os.str();
	}
	/**
	 *
	 */
	RobotWorld::~RobotWorld()
	{
		// No notification while I am in the destruction mode!
		disableNotification();
		unpopulate();
	}

} // namespace Model
