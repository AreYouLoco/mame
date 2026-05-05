// license:BSD-3-Clause
// copyright-holders:AreYouLoco?
/****************************************************************************

    Korg SH-3 Based Electribe
    
    Skeleton driver

****************************************************************************/

#include "cpu/sh/sh7709s.h"
#include "emu.h"
//Prepare for display
//#include "emupal.h"
//#include "screen.h"
//#include "video/hd44780.h"

namespace {

class korg_sh3_state : public driver_device
{
public:
	korg_sh3_state(const machine_config &mconfig, device_type type, const char *tag)
		: driver_device(mconfig, type, tag)
		, m_maincpu(*this, "maincpu")
	{ }

	void korg_sh3(machine_config &config);

private:
	required_device<sh7709s_device> m_maincpu;

	void main_map(address_map &map);
};

void korg_sh3_state::main_map(address_map &map)
{
	// Area 0: NOR Flash (Mapped to 2MB based on file size)
	map(0xa0000000, 0xa01fffff).rom().region("maincpu", 0);

	// Area 3: SDRAM (32MB as identified from the MT48LC8M16A2 chips)
	map(0x0c000000, 0x0dffffff).ram().share("sdram");
    
	// Area 1 or 2: NAND Interface (Likely base address, adjust if debugger logs unmapped reads)
	// map(0x14000000, 0x1400000f)... will go here once traced
}

void korg_sh3_state::korg_sh3(machine_config &config)
{
	// SH7709S CPU - Clock frequency is an estimate, adjust based on crystal
	SH7709S(config, m_maincpu, 100000000); 
	m_maincpu->set_addrmap(AS_PROGRAM, &korg_sh3_state::main_map);
}

// ROM Definitions
// Replace hashes with actual values or use NO_DUMP during testing
ROM_START( korgesx )
	// The CPU starts executing at 0xa0000000 (Area 0)
	ROM_REGION( 0x200000, "maincpu", 0 )
	ROM_LOAD( "nor_dump_good.bin", 0x0000, 0x200000, CRC(86d88306) SHA1(478bb3e416396c7976e4dcd93192afe023ce6f0c) )

	// The NAND data region (132MB)
	// Note: We don't map this directly to the CPU bus yet; it's a data source for the NAND controller.
	ROM_REGION( 0x8400000, "nand", 0 )
	ROM_LOAD( "nand_good.bin", 0x0000, 0x8400000, CRC(f4955faf) SHA1(1b0251328e7560045e539119daf199556563b20a) )
ROM_END

} // anonymous namespace

// System Drivers
// Syntax: SYST(year, name, parent, compat, config, inputs, state, init, company, name, flags)
SYST( 2000, korgesx, 0, 0, korg_sh3, 0, korg_sh3_state, empty_init, "Korg", "SH-3 Prototype", MACHINE_NO_SOUND | MACHINE_NOT_WORKING | MACHINE_IS_BIOS_ROOT | MACHINE_MECHANICAL | MACHINE_IS_INCOMPLETE )