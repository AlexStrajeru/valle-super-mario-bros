#include "Sprites/PlayerFrames.h"

#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

namespace PlayerFrames
{
	namespace
	{
		using Rows = std::vector<std::string>;

		Rows Blank(std::size_t rowCount)
		{
			return Rows(rowCount, std::string(PixelsPerTile, PixelArt::Transparent));
		}

		// The parts stacked top to bottom, so heads and torsos are drawn once and shared.
		PixelArt Stack(std::initializer_list<Rows> parts)
		{
			Rows rows;
			for (const Rows& part : parts)
			{
				rows.insert(rows.end(), part.begin(), part.end());
			}
			return PixelArt(std::move(rows));
		}

		// Small form: an 8-row head over 7-row bodies, under one blank row.
		const Rows SmallHead = {
			"......KKKK......",
			"....KKCCCCKK....",
			"...KCCCCCCCCK...",
			"...KCCCCCCCCCKK.",
			"...KHHSSSSKKKK..",
			"...KHSSSSWKSK...",
			"...KHSSSSSSSK...",
			"....KSSSSSSK....",
		};
		const Rows SmallIdleBody = {
			"...KKCOOOOCKK...",
			"..KSCCOWWOCCSK..",
			"..KSKOOOOOOKSK..",
			"...KKOOOOOOKK...",
			"....KOOKKOOK....",
			"...KHHHK.KHHHK..",
			"...KKKKK.KKKKK..",
		};
		const Rows SmallContactBody = {
			"...KKCOOOOCKK...",
			"..KSCCOWWOCCSK..",
			"..KSKOOOOOOKSK..",
			"...KKOOOOOOKK...",
			"...KOOK..KOOK...",
			"..KHHHK..KHHHK..",
			"..KKKKK..KKKKK..",
		};
		const Rows SmallPassingBody = {
			"...KKCOOOOCKK...",
			"...KCCOWWOCSK...",
			"...KSOOOOOOKK...",
			"....KOOOOOOK....",
			".....KOOOOK.....",
			"....KHHHHHHK....",
			"....KKKKKKKK....",
		};
		const Rows SmallStrideBody = {
			"...KKCOOOOCKK...",
			"..KSCCOWWOCCSK..",
			"..KSKOOOOOOKSK..",
			"...KKOOOOOOKK...",
			"..KOOK....KOOK..",
			".KHHHK....KHHHK.",
			".KKKKK....KKKKK.",
		};
		// Running: arms pumping and a longer stride than walking.
		const Rows SmallRunReachBody = {
			"...KKCOOOOCKK...",
			"..KCCCOWWOCSSK..",
			"..KSKOOOOOOKKK..",
			"...KKOOOOOOK....",
			".KOOK....KOOK...",
			"KHHK......KHHHK.",
			"KKK.......KKKKK.",
		};
		const Rows SmallRunPassingBody = {
			"...KKCOOOOCKK...",
			"...KCCOWWOCSK...",
			"...KSOOOOOOKK...",
			"....KOOOOOOK....",
			"....KOOKKOOOK...",
			"....KHHK.KHHHK..",
			"....KKKK.KKKKK..",
		};
		const Rows SmallRunPushBody = {
			"...KKCOOOOCKK...",
			"..KSSCOWWOCCK...",
			"..KKKOOOOOOKSK..",
			"....KOOOOOOKK...",
			"...KOOK...KOOK..",
			"..KHHHK..KHHK...",
			"..KKKKK..KKKK...",
		};
		const Rows SmallJumpBody = {
			".KKKCOOOOCKKK...",
			"KSSCCOWWOCCSSK..",
			".KKKOOOOOOKKK...",
			"...KOOOOOOOK....",
			"..KOOK..KOOK....",
			".KHHK....KHHK...",
			".KKK......KKK...",
		};
		// Falling: arms out, legs hanging together.
		const Rows SmallFallBody = {
			".KKKCOOOOCKKK...",
			"KSKCCOWWOCCKSK..",
			"KK.KOOOOOOOK.KK.",
			"...KOOOOOOOK....",
			"....KOOKKOOK....",
			"....KHHKKHHK....",
			"....KKKKKKKK....",
		};
		const Rows SmallSkidBody = {
			"..KKCOOOOCKK....",
			".KSCCOWWOCCSK...",
			".KSKOOOOOOKSK...",
			"..KKOOOOOOOKK...",
			"....KOOKKOOOK...",
			"....KHHHK.KHHHK.",
			"....KKKKK.KKKKK.",
		};
		const Rows SmallCrouchBody = {
			"...KKCOOOOCKK...",
			"..KSCOOWWOOCSK..",
			"..KKOOOOOOOOKK..",
			".KHHHKOOOOKHHHK.",
			".KKKKKKKKKKKKKK.",
		};
		// Facing the player, arms up.
		const Rows SmallDead = {
			"..KK........KK..",
			".KSSK.KKKK.KSSK.",
			".KSSKKCCCCKKSSK.",
			"..KSKCCCCCCKSK..",
			"..KSKCCCCCCKSK..",
			"...KKHSSSSHKK...",
			"....KSWSSWSK....",
			"....KSKSSKSK....",
			"....KSSKKSSK....",
			"....KKSSSSKK....",
			"...KCCOOOOCCK...",
			"...KCOWOOWOCK...",
			"...KOOOOOOOOK...",
			"...KOOOKKOOOK...",
			"...KHHHK.KHHHK..",
			"...KKKKK.KKKKK..",
		};

		// Big form: a 12-row head over 20-row bodies; most bodies share the torso and change the legs.
		const Rows BigHead = {
			"......KKKKK.....",
			"....KKCCCCCKK...",
			"...KCCCCCCCCCK..",
			"..KCCCCCCCCCCCK.",
			"..KCCCCCCCCCCCCK",
			"..KHHHSSSSKKKKK.",
			"..KHHSSSSSWKSK..",
			"..KHHSSSSSWKSK..",
			"..KHSSSSSSSSSK..",
			"...KSSSSSSSSK...",
			"....KSSSSSSK....",
			"....KKKSSKKK....",
		};
		const Rows BigTorso = {
			"...KKCCCCCCKK...",
			"..KCCCCCCCCCCK..",
			".KCCCOCCCCOCCCK.",
			".KCCCOCCCCOCCCK.",
			".KSKCOOOOOOCKSK.",
			".KSKOOWOOWOOKSK.",
			".KSKOOOOOOOOKSK.",
			".KSKOOOOOOOOKSK.",
			"..KKOOOOOOOOKK..",
			"...KOOOOOOOOK...",
			"...KOOOOOOOOK...",
		};
		const Rows BigIdleLegs = {
			"...KOOOKKOOOK...",
			"...KOOOKKOOOK...",
			"...KOOOKKOOOK...",
			"...KOOOKKOOOK...",
			"...KOOOKKOOOK...",
			"..KHHHHKKHHHHK..",
			"..KHHHHKKHHHHK..",
			".KHHHHHKKHHHHHK.",
			".KKKKKKKKKKKKKK.",
		};
		const Rows BigContactLegs = {
			"...KOOOKKOOOK...",
			"..KOOOK..KOOOK..",
			"..KOOK....KOOK..",
			".KOOK......KOOK.",
			".KOOK......KOOK.",
			"KHHHK......KHHHK",
			"KHHHK......KHHHK",
			"KHHHHK....KHHHHK",
			"KKKKKK....KKKKKK",
		};
		const Rows BigPassingLegs = {
			"....KOOOOOOK....",
			"....KOOOOOOK....",
			".....KOOOOK.....",
			".....KOOOOK.....",
			".....KOOOOK.....",
			"....KHHHHHHK....",
			"....KHHHHHHK....",
			"...KHHHHHHHHK...",
			"...KKKKKKKKKK...",
		};
		const Rows BigStrideLegs = {
			"...KOOOKKOOOK...",
			"...KOOK..KOOK...",
			"..KOOK....KOOK..",
			"..KOOK....KOOK..",
			"..KOOK....KOOK..",
			".KHHHK....KHHHK.",
			".KHHHK....KHHHK.",
			".KHHHHK..KHHHHK.",
			".KKKKKK..KKKKKK.",
		};
		const Rows BigRunReachLegs = {
			"...KOOOKKOOOK...",
			"..KOOOK..KOOOK..",
			".KOOOK....KOOOK.",
			".KOOK......KOOK.",
			"KOOK........KOOK",
			"KHHK.......KHHHK",
			"KHHK.......KHHHK",
			"KHHHK......KHHHK",
			"KKKKK......KKKKK",
		};
		const Rows BigRunPassingLegs = {
			"....KOOOOOOK....",
			"....KOOOOOOK....",
			"....KOOOKOOOK...",
			"....KOOK.KOOOK..",
			"....KOOK..KOOK..",
			"....KHHK..KOOK..",
			"...KHHHK..KHHHK.",
			"...KHHHK..KHHHK.",
			"...KKKKK..KKKKK.",
		};
		const Rows BigRunPushLegs = {
			"...KOOOKKOOOK...",
			"...KOOOK.KOOOK..",
			"..KOOOK...KOOOK.",
			".KOOOK.....KOOK.",
			".KOOK......KOOK.",
			"KHHHK......KHHK.",
			"KHHHK......KHHK.",
			"KHHHK.....KHHHK.",
			"KKKKK.....KKKKK.",
		};
		const Rows BigSkidLegs = {
			"...KOOOKKOOOK...",
			"....KOOOKKOOOK..",
			".....KOOOKKOOOK.",
			".....KOOOKKOOOK.",
			"......KOOK.KOOK.",
			".....KHHHKKHHHHK",
			".....KHHHKKHHHHK",
			".....KHHHKKHHHHK",
			".....KKKKKKKKKKK",
		};
		// The belly under raised arms, shared by the jump and the fall.
		const Rows BigArmsUpBelly = {
			"...KCOOOOOOCK...",
			"...KOOWOOWOOK...",
			"...KOOOOOOOOK...",
			"...KOOOOOOOOK...",
			"...KOOOOOOOOK...",
			"...KOOOOOOOOK...",
		};
		const Rows BigJumpShoulders = {
			"...KKCCCCCCKK...",
			".KKCCCCCCCCCCKK.",
			"KSSCCOCCCCOCCSSK",
			".KKCCOCCCCOCCKK.",
		};
		const Rows BigJumpLegs = {
			"..KOOOOKKOOOOK..",
			"..KOOOK..KOOOK..",
			".KOOOK....KOOOK.",
			".KOOK......KOOK.",
			".KOOK......KOOK.",
			".KOOK......KOOK.",
			"KHHHK......KHHHK",
			"KHHHK......KHHHK",
			"KHHHK......KHHHK",
			"KKKKK......KKKKK",
		};
		const Rows BigFallShoulders = {
			"...KKCCCCCCKK...",
			"KK.KCCCCCCCCK.KK",
			"KSKCCOCCCCOCCKSK",
			".KKCCOCCCCOCCKK.",
		};
		const Rows BigFallLegs = {
			"...KOOOKKOOOK...",
			"...KOOOKKOOOK...",
			"...KOOOKKOOOK...",
			"....KOOK.KOOK...",
			"....KOOK.KOOK...",
			"....KOOK.KOOK...",
			"...KHHHK.KHHHK..",
			"...KHHHK.KHHHK..",
			"...KHHHK.KHHHK..",
			"...KKKKK.KKKKK..",
		};
		const Rows BigCrouchBody = {
			"..KKCCCCCCCCKK..",
			".KSKCOOOOOOCKSK.",
			".KSKOOWOOWOOKSK.",
			".KSKOOOOOOOOKSK.",
			"..KKOOOOOOOOKK..",
			".KOOOOOOOOOOOOK.",
			".KOOOOKKKKOOOOK.",
			"KHHHHK....KHHHHK",
			"KHHHHK....KHHHHK",
			"KKKKKK....KKKKKK",
		};
	} // namespace

	// Both sets list their frames in EFrame order.
	static_assert(ToIndex(EFrame::Count) == 12, "update SmallFrames and BigFrames when EFrame changes");

	const FrameSet& SmallFrames()
	{
		// Built on first use, so there is no static initialisation order problem.
		static const FrameSet frames = {
			Stack({Blank(1), SmallHead, SmallIdleBody}),
			Stack({Blank(1), SmallHead, SmallContactBody}),
			Stack({Blank(1), SmallHead, SmallPassingBody}),
			Stack({Blank(1), SmallHead, SmallStrideBody}),
			Stack({Blank(1), SmallHead, SmallRunReachBody}),
			Stack({Blank(1), SmallHead, SmallRunPassingBody}),
			Stack({Blank(1), SmallHead, SmallRunPushBody}),
			Stack({Blank(1), SmallHead, SmallJumpBody}),
			Stack({Blank(1), SmallHead, SmallFallBody}),
			Stack({Blank(1), SmallHead, SmallSkidBody}),
			Stack({Blank(3), SmallHead, SmallCrouchBody}),
			Stack({SmallDead}),
		};
		return frames;
	}

	const FrameSet& BigFrames()
	{
		static const FrameSet frames = {
			Stack({BigHead, BigTorso, BigIdleLegs}),
			Stack({BigHead, BigTorso, BigContactLegs}),
			Stack({BigHead, BigTorso, BigPassingLegs}),
			Stack({BigHead, BigTorso, BigStrideLegs}),
			Stack({BigHead, BigTorso, BigRunReachLegs}),
			Stack({BigHead, BigTorso, BigRunPassingLegs}),
			Stack({BigHead, BigTorso, BigRunPushLegs}),
			Stack({BigHead, BigJumpShoulders, BigArmsUpBelly, BigJumpLegs}),
			Stack({BigHead, BigFallShoulders, BigArmsUpBelly, BigFallLegs}),
			Stack({BigHead, BigTorso, BigSkidLegs}),
			Stack({Blank(10), BigHead, BigCrouchBody}),
			// A player who dies while big looks the same as a small one, standing on the same feet.
			Stack({Blank(BigHeight - SmallHeight), SmallDead}),
		};
		return frames;
	}
} // namespace PlayerFrames
