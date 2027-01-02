#pragma once
struct LandingProbe {
    int decals,cleared,dust,sounds,shakes,peds,cars,unfrozen,ragdoll;
    bool inAir,wet,unloaded,noGround,reject;
    float diameter,life,carPush,vertical;
} landProbe;

bool impactCall(){
    auto& p=landProbe;
    switch(code){
    case 0x9CD27B0045628463ULL:response[0]=now;return true;
    case 0x886E37EC497200B6ULL:response[0]=p.inAir;return true;
    case 0xCFB0A0D8EDD145A3ULL:response[0]=p.wet;return true;
    case 0xC906A7DAB05C8D2BULL:
        assert(argc==6&&value(args[2])==frame.pos.z+1&&!args[4]&&!args[5]);
        *reinterpret_cast<float*>(args[3])=-altitude;
        response[0]=!p.noGround;return true;
    case Fx::GroundBreaks::addDecal:
        if(args[0]!=1030)return false;
        assert(argc==20&&fabs(value(args[3])+altitude-.02f)<.0001f);
        assert(!args[4]&&!args[5]&&value(args[6])==-1&&!args[7]&&value(args[8])==1&&!args[9]);
        p.diameter=value(args[10]);p.life=value(args[16]);
        assert(p.diameter==value(args[11])&&p.diameter>=3&&p.diameter<=8&&p.life==60);
        ++p.decals;response[0]=p.reject?0:100+p.decals;return true;
    case Fx::GroundBreaks::decalAlive:
        if(args[0]<=100)return false;
        response[0]=1;return true;
    case Fx::GroundBreaks::removeDecal:
        if(args[0]<=100)return false;
        ++p.cleared;return true;
    case HAS_NAMED_PTFX_ASSET_LOADED:
        if(!is(Text(args[0]),"core"))return false;
        response[0]=!p.unloaded;return true;
    case START_PARTICLE_FX_NON_LOOPED_AT_COORD:
        if(!is(Text(args[0]),"ent_dst_concrete_large"))return false;
        assert(is(selectedAsset,"core")&&value(args[7])>0);
        ++p.dust;response[0]=1;return true;
    case 0x8D8686B622B88120ULL:
        if(!is(Text(args[1]),"LANDING_GEAR_HARD"))return false;
        assert(argc==9&&int(args[0])==-1);
        ++p.sounds;return true;
    case SHAKE_GAMEPLAY_CAM:
        if(!is(Text(args[0]),"SMALL_EXPLOSION_SHAKE"))return false;
        assert(value(args[1])>0&&value(args[1])<=.35f);
        ++p.shakes;return true;
    case 0x1218E6886D3D8327ULL:
        if(args[0]!=22)return false;
        response[0]=1;return true;
    case 0x22AC59A870E6A669ULL:
        assert(argc==3&&args[0]==22&&int(args[1])==-1);
        response[0]=1;return true;
    case FREEZE_ENTITY_POSITION:
        if(args[0]!=22)return false;
        assert(!args[1]);++p.unfrozen;return true;
    case IS_PED_IN_ANY_VEHICLE:response[0]=args[0]==13;return true;
    case IS_ENTITY_DEAD:
        if(args[0]!=14)return false;
        response[0]=1;return true;
    case IS_PED_A_PLAYER:response[0]=args[0]==15;return true;
    case GET_ENTITY_COORDS:
        if(args[0]==12){fp(-altitude,2);return true;} // coincident centre
        if(args[0]==16){fp(100);return true;} // beyond radius
        return false;
    case SET_PED_TO_RAGDOLL:
        assert(argc==7&&args[0]==12&&args[1]==2500&&args[2]==2500&&!args[3]);
        ++p.ragdoll;return true;
    case BodyImpacts::applyForce:
        assert(argc==14&&args[1]==1&&!args[9]&&args[10]&&args[11]&&!args[12]&&args[13]);
        if(args[0]==22){
            assert(value(args[7])==-.3f&&value(args[3])>0&&value(args[4])>0);
            p.carPush=value(args[3]);++p.cars;assert(p.cars==p.unfrozen);
        }else{
            assert(args[0]==12&&value(args[2])==0&&value(args[3])==0);
            p.vertical=value(args[4]);assert(std::isfinite(p.vertical)&&p.vertical>0);
            ++p.peds;assert(p.peds==p.ragdoll);
        }
        return true;
    default:return false;
    }
}
