UnknownDescriptionList_00490E00::~UnknownDescriptionList_00490E00()
{
    if (Entries) {
        for (int i=0; i<Count; ++i) {
            if (Entries[i].unknown_0c) {
                delete [] Entries[i].Name;
                delete [] Entries[i].unknown_40;
                delete [] Entries[i].unknown_0c;
            }
            for (int j=0; j<Entries[i].unknown_28.Count(); ++j) {
                delete [] Entries[i].unknown_28[j];
            }
            Entries[i].unknown_28.Clear();
            for (j=0; j<Entries[i].unknown_10.Count(); ++j) {
                delete [] Entries[i].unknown_10[j];
            }
            Entries[i].unknown_10.Clear();
        }
        delete [] Entries;
        Entries = 0;
        Initialized = false;
    }
}
