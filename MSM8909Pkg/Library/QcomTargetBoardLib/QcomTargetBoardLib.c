#include <Base.h>
#include <Library/LKEnvLib.h>
#include <Chipset/board.h>
#include <Chipset/baseband.h>
#include <Chipset/smem.h>
#include <Target/display.h>
#include <Library/QcomTargetBoardLib.h>

/* Detect the target type */
void target_detect(struct board_data *board)
{
	
}

/* Detect the modem type */
void target_baseband_detect(struct board_data *board)
{
	uint32_t baseband;
	uint32_t platform;
	uint32_t platform_subtype;

	platform         = board->platform;
	platform_subtype = board->platform_subtype;

	switch(platform_subtype)
	{
	case HW_PLATFORM_SUBTYPE_UNKNOWN:
			break;
	case HW_PLATFORM_SUBTYPE_SKUAA:
			break;
	case HW_PLATFORM_SUBTYPE_SKUF:
			break;
	case HW_PLATFORM_SUBTYPE_SKUAB:
			break;
	case HW_PLATFORM_SUBTYPE_SKUG:
			break;
	case HW_PLATFORM_SUBTYPE_QVGA:
			break;
	default:
			dprintf(CRITICAL, "Platform Subtype : %u is not supported\n", platform_subtype);
			ASSERT(0);
	};

	switch(platform) {
	case MSM8826:
	case MSM8626:
	case MSM8226:
	case MSM8926:
	case MSM8126:
	case MSM8326:
	case MSM8528:
	case MSM8628:
	case MSM8228:
	case MSM8928:
	case MSM8128:
			baseband = BASEBAND_MSM;
			break;
	case APQ8026:
	case APQ8028:
			baseband = BASEBAND_APQ;
			break;
	default:
			dprintf(CRITICAL, "Platform type: %u is not supported\n", platform);
			ASSERT(0);
	};
}
