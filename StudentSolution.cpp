/*
 * WRITTEN BY 
 * AIDEN WATT
 * SAMUEL ESARZA
 * THOMAS GUIMARAES
 */

#include "acequia_manager.h"
#include "gate_controller.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int NUM_TURNOUTS = 6;


string turnouts[NUM_TURNOUTS] = {"TO-1A", "TO-1B", "TO-1C", "TO-2A", "TO-2B", "TO-3A"};


//returns how much water a resident still needs
double remaining_need(Resident* r)
{
	double need = r->getDemand() - r->getReceived();

	if (need < 0.0)
	{
		need = 0.0;
	}

	return need;
}

//updates the turnouts at each step at first wanted a ratio between the ones that were getting full
//near the front and the empty ones at the back so they would all fill at nearly the same time
//but a straight ratio wasnt enough so started multiplying that ratio and it ment the low ones
//get more water than the front ones could probably make the opening numbera whole method but
//too small to feel right
void update_turnouts(GateController* ctrl, vector<Resident*> residents)
{
	double max_need = 0.0;

	for (int i = 0; i < NUM_TURNOUTS; i++)
	{
		if (remaining_need(residents[i]) > max_need)
		{
			max_need = remaining_need(residents[i]);
		}
	}
	for (int i = 0; i < NUM_TURNOUTS; i++)
	{
		double need = remaining_need(residents[i]);

		if (need > 0.0)
		{
			double ratio = need / max_need;

			double opening = 1.0;

			for(int j = 0; j < 10; j++)
			{
				opening = opening * ratio;
			}
			
			ctrl->setOpening(turnouts[i], opening);
		}
		else
		{
			ctrl->closeGate(turnouts[i]);
		}
	}
}

//manages the check gates and calles the manager and the step counter
void solveProblems(WaterManager& manager)
{
	GateController* ctrl = manager.getController();
	if (ctrl == nullptr)
	{
		return;
	}

	vector<Resident*> residents = manager.getResidents();

	while (!manager.allResidentsSatisfied() && manager.hasStepsRemaining())
	{
		int step = manager.getStepCount();

		update_turnouts(ctrl, residents);
		
		ctrl->openGate("CHK-1", 1.0);
		ctrl->openGate("CHK-2", 1.0);

		cout << "Step: " << step << endl;
		manager.printNetworkReport();

		manager.step();
	}

	for (int i = 0; i < NUM_TURNOUTS; i++)
	{
		ctrl->closeGate(turnouts[i]);
	}
}
