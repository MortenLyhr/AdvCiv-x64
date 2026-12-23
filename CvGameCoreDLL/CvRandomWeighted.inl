// openciv4: moved from CvRandom.h; needs ScaledNum and IntegerConversion declared
// advc.304:
template<class ItemType>
ItemType* CvRandom::weightedChoice(std::vector<ItemType*> const& kItems,
	std::vector<int> const* pWeights)
{
	std::vector<int> aiLowPrecisionWeights;
	int iTotal = 0;
	if (pWeights == NULL)
		iTotal = (int)kItems.size();
	else
	{
		FAssert(pWeights->size() == kItems.size());
		for (size_t i = 0; i < pWeights->size(); i++)
			iTotal += (*pWeights)[i];
		FAssertMsg(iTotal >= 0, "overflow?");
		// This we'll need to be able to recover from I think:
		int const iRange = safeIntCast<int>(getRange());
		if (iTotal > iRange)
		{
			scaled rDownScaleFactor(iRange, iTotal);
			rDownScaleFactor.decreaseTo(1 - scaled::epsilon());
			aiLowPrecisionWeights = *pWeights; // copy
			pWeights = &aiLowPrecisionWeights;
			iTotal = 0; // recompute
			for (size_t i = 0; i < aiLowPrecisionWeights.size(); i++)
			{
				aiLowPrecisionWeights[i] = (aiLowPrecisionWeights[i] *
						rDownScaleFactor).floor();
				iTotal += aiLowPrecisionWeights[i];
			}
			FAssert(iTotal > 0 && iTotal <= iRange);
		}
	}
	if (iTotal == 0)
		return NULL;
	int iRoll = get(iTotal, "weightedChoice");
	if (pWeights == NULL)
		return kItems[iRoll];
	for (size_t i = 0; i < kItems.size(); i++)
	{
		iRoll -= (*pWeights)[i];
		if (iRoll < 0)
			return kItems[i];
	}
	FErrorMsg("Negative weights?");
	return NULL;
}

