    case 0x8D8686B622B88120ULL:
        assert(argc==9&&int(args[0])==-1&&is(Text(args[1]),"WATER_SPLASH_GENERIC"));
        assert(fabs(value(args[4])-waterLevel-waveOffset)<.0001f);
        ++boatFx.splashes;break;
    case 0x2F844A8B08D76685ULL:
        assert(argc==3&&is(Text(args[0]),"FAMILY1_BOAT")&&!boatFx.bank);
        ++boatFx.bankRequests;boatFx.bank=boatFx.loaded;response[0]=boatFx.bank;break;
    case 0x77ED170667F50170ULL:
        assert(boatFx.bank&&!boatFx.slot&&is(Text(args[0]),"FAMILY1_BOAT"));
        boatFx.bank=false;break;
    case 0x430386FE9BF80B45ULL:
        assert(boatFx.bank&&!boatFx.slot);
        if(boatFx.denySlot){response[0]=Word(-1);break;}
        boatFx.slot=true;boatFx.stopped=false;++boatFx.allocated;
        response[0]=0;break; // zero is a valid slot
    case 0xE65F427EB70AB1EDULL:
        assert(argc==6&&boatFx.slot&&args[0]==0&&is(Text(args[1]),"BOAT_WATER_LOOP"));
        assert(int(args[2])==frame.hero&&is(Text(args[3]),"FAMILY1_BOAT"));
        boatFx.finished=false;break;
    case 0xAD6B3148A78AE9B6ULL:
        assert(boatFx.slot&&args[0]==0&&value(args[2])>=0&&value(args[2])<=1);
        if(is(Text(args[1]),"Volume"))boatFx.volume=value(args[2]);
        else{assert(is(Text(args[1]),"Speed"));boatFx.speed=value(args[2]);}
        break;
    case 0xFCBDCE714A7C88E5ULL:
        assert(boatFx.slot&&args[0]==0);response[0]=boatFx.finished;break;
    case 0xA3B0C41BA5CC0BB5ULL:
        assert(boatFx.slot&&!boatFx.stopped&&args[0]==0);boatFx.stopped=true;break;
    case 0x353FC880830B88FAULL:
        assert(boatFx.slot&&boatFx.stopped&&args[0]==0);
        ++boatFx.released;boatFx.slot=false;break;
