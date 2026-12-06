#include "snapshot_builder.hpp"
#include <stdexcept>

#define INVALID_TYPE "An attempt to create an information container from an invalid type."
#define STATUSES_COUNT 6

Snapshot SnapshotBuilder::Build(World& world, Position_t camera_coords, Robot* active_robot, SnapshotConfig cfg){  
    Snapshot snapshot = Snapshot(camera_coords, active_robot->GetCoords(), cfg);

    int field_x;
    int field_y;
    int offset_y = snapshot.window_height/2;
    int offset_x = snapshot.window_width/2;

    GameField& field = world.GetField();
    Registry& registy = world.GetRegistry();

    RenderTile tile;
    for (int y = 0; y < snapshot.window_height; y++){
        for (int x = 0; x < snapshot.window_width; x++){
            field_x = camera_coords.x-offset_x+x;
            field_y = camera_coords.y-offset_y+y;
            Position_t field_coords = {field_x, field_y};
            if (
                field.InBounds(field_coords) && 
                (field.InViewRadiusFilter(active_robot->GetCoords(), active_robot->GetViewRadius(), field_coords) ||
                field.WallIsExplored(active_robot->IsEnemy(), field_coords))){
                
                Cell* cell = field.GetCell(field_coords); 
                tile = RenderTile(cell->GetTerrainType(), cell->GetInaccessibility());
                transferStatusesToTile(tile, *cell);

                tile.AddItem(cell->GetItemContainer());
            } else tile = RenderTile();
            snapshot.SetRenderTile(tile, {x, y});
        }
    }
    std::vector<Entity*> entities_to_render = registy.GetEntitiesAtRectangle(camera_coords, offset_x, offset_y);
    for (auto entity_ptr : entities_to_render){
        std::vector<Position_t> bounding_coords = entity_ptr->GetBoundingCoords();
        std::vector<Position_t> viewed_coords = field.InViewRadiusFilter(active_robot->GetCoords(), 
                                                                            active_robot->GetViewRadius(),
                                                                            bounding_coords);
        for (Position_t view : viewed_coords){
            Position_t window_position = {view.x-camera_coords.x+offset_x, view.y-camera_coords.y+offset_y};
            snapshot.AddEntityOnTile(make_entity_data_(entity_ptr, view), window_position);  
        }
    } 
    return snapshot;
}

std::variant<RobotDataContainer, FactoryDataContainer> SnapshotBuilder::make_entity_data_(Entity* entity, Position_t real_coords){
    if (Robot* robot = dynamic_cast<Robot*>(entity)){
        RobotDataContainer result = {
            robot->GetLevel(),
            robot->GetFaction(),
            robot->GetType(),
            robot->GetCurHealth(),
            robot->GetMaxHealth(),
            robot->GetAttack(),
            robot->GetAttackCost(),
            robot->GetCurEnergy(),
            robot->GetMaxEnergy(),
            robot->GetCurStamina(),
            robot->GetCurExp(),
            robot->GetExpToAdvance(),
            robot->GetCoords(),
            robot->getUpgradeAbilityCost(),
            robot->getAbilityLevelsARHT(),
            GetStatusContainers(robot),
            GetItemContainers(robot),
        };
        return result;
    }
    if (Factory* factory = dynamic_cast<Factory*>(entity)){
        Position_t entity_coords = factory->GetCoords();
        EntityAngles angle;
        if (real_coords-entity_coords == Position_t{0, 0}){
            angle = EntityAngles::BOTTOM_LEFT;
        } else if (real_coords-entity_coords == Position_t{1, 0}){
            angle = EntityAngles::BOTTOM_RIGHT;
        } else if (real_coords-entity_coords == Position_t{0, 1}){
            angle = EntityAngles::TOP_LEFT;
        } else {
            angle = EntityAngles::TOP_RIGHT;
        }
        FactoryDataContainer result = {
            factory->GetLevel(),
            factory->GetFaction(),
            factory->GetType(),
            factory->GetCurHealth(),
            factory->GetMaxHealth(),
            entity_coords,
            real_coords,
            angle,
        };
        return result;
    }

    throw std::invalid_argument(INVALID_TYPE);
}

std::vector<StatusContainer> SnapshotBuilder::GetStatusContainers(Robot* robot){
    std::vector<StatusContainer> arr;
    arr.reserve(STATUSES_COUNT);

    for (StatusType s : {StatusType::Burning, StatusType::Overload, StatusType::Shield,
                         StatusType::Slowdown, StatusType::Strength, StatusType::Grasping}){
        std::unique_ptr<Status>* status = robot->FindStatus(s);
        if (!status) continue;
        arr.push_back(status->get()->GetStatusContainer());
    }
    return arr; 
}

std::vector<ItemContainer> SnapshotBuilder::GetItemContainers(Robot* robot){
    std::vector<ItemContainer> result;
    const std::unique_ptr<Inventory>& inventory = robot->GetInventory();

    if (!inventory.get()) return result;
    for (auto& item : inventory.get()->GetItems()){
        result.push_back(ItemContainer(item.get()->GetType()));
    }
    return result;
}

void SnapshotBuilder::transferStatusesToTile(RenderTile& tile, Cell& cell){
    std::vector<std::unique_ptr<Status>>& cell_statuses = cell.GetCellStatuses();

    Burning* bs;
    Overload* os;
    Shield* ss;
    Slowdown* sls;
    StatusContainer cont;
    for (auto& s : cell_statuses){
        switch (s.get()->GetType()) {
                case StatusType::Burning:
                    bs = static_cast<Burning*>(s.get()); 
                    tile.AddStatus(StatusContainer(bs->GetType(), bs->GetDamage(), bs->GetDuration()));
                    break;
                case StatusType::Overload:
                    os = static_cast<Overload*>(s.get()); 
                    tile.AddStatus(StatusContainer(os->GetType()));
                    break;
                case StatusType::Shield:
                    ss = static_cast<Shield*>(s.get()); 
                    tile.AddStatus(StatusContainer(ss->GetType(), ss->GetPower()));
                    break;
                case StatusType::Slowdown:
                    sls = static_cast<Slowdown*>(s.get()); 
                    cont = StatusContainer(sls->GetType(), 0, sls->GetDuration());
                    cont.ResetPower();
                    tile.AddStatus(cont);
                    break;
                default:
                    throw std::runtime_error("Попытка отрисовать недопустимый тип статуса");
                }
    } 

}

