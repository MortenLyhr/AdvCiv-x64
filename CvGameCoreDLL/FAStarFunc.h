#pragma once

#ifndef F_ASTAR_FUNC_H
#define F_ASTAR_FUNC_H

                                                                                    
                                                                            
                                                                                 
                                                                            
                                                                         
                                                                        
                                                       

class FAStarNode;
class FAStar;

BOOL pathDestValid(int iToX, int iToY, void const* pointer, FAStar* finder);
int pathHeuristic(int iFromX, int iFromY, int iToX, int iToY);
int pathCost(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
BOOL pathValid(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
BOOL pathAdd(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);

// StepFinder ...
BOOL stepDestValid(int iToX, int iToY, void const* pointer, FAStar* finder);
BOOL stepValid(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
BOOL stepAdd(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
int stepHeuristic(int iFromX, int iFromY, int iToX, int iToY);
int stepCost(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
// BETTER_BTS_AI_MOD, 11/30/08, jdog5000:  (advc.pf: Deleted on 21 Oct 2020)
//BOOL teamStepValid(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);

// RouteFinder
BOOL routeValid(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
// BorderFinder
BOOL borderValid(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
// AreaFinder ... (advc.030: Unused unless PASSABLE_AREAS GlobalDefine is set)
BOOL areaValid(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
BOOL joinArea(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
// PlotGroupFinder ... (advc.pf: Now likely unused)
BOOL plotGroupValid(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
BOOL countPlotGroup(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
// IrrigatedFinder ...
BOOL potentialIrrigation(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
BOOL checkFreshWater(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);
BOOL changeIrrigated(FAStarNode* parent, FAStarNode* node, int data, void const* pointer, FAStar* finder);

#endif
