#ifndef omuPrimUtils_T
#define omuPrimUtils_T

#include <omuPrimUtils.h>

template <class Arg>
omuPrimitive* omuReturnPrim(const cowList<Arg>& a)
{
    omuPrimTuple* result = new omuPrimTuple(a.Length());

    for (int i = 0; i < a.Length(); ++i)
        result->Put(a.ConstGet(i));

    return result;
}

template <class Value>
omuPrimitive* omuReturnPrim(const cow2DArray<Value>& a)
{
    omuPrimTuple* row = new omuPrimTuple(a.Rows());
    for (int i = 0; i < a.Rows(); ++i)
    {
        omuPrimTuple col(a.Cols());
        for (int j = 0; j < a.Cols(); j++)
        {
            col.Put(a.ConstGet(i, j));
        }
        row->Put(col);
    }
    return row;
}

template <class Arg>
void omuGet(omuArguments& args, cow2DArray<Arg>& a, const QString& name)
{
    omuPrimTuple values;
    args.Get(values, name);
    if (args.ErrorOnPrevious())
        return;

    omuArguments newArgs(1);
    newArgs.Put(values);
    newArgs.Begin();
    omuGet<Arg>(newArgs, a);
    newArgs.End();
}

template <class Value>
void omuGetIrregular(omuPrimTuple& args, cow2DArray<Value>& a)
{
    omuPrimTuple row;
    omuPrimTuple col;
    args.Get(row);

    int maxNCols = 0;
    int nrows = row.Length();
    if (nrows)
    {
        row.Begin();
        for (int i = 0; i < row.Length(); ++i)
        {
            row.Get(col);
            if (col.Length() > maxNCols)
                maxNCols = col.Length();
        }
        row.End();

        row.Begin();
        row.Get(col);
        if (col.Length())
        {
            cow2DArray<Value> result(nrows, maxNCols);
            Value temp;
            for (int i = 0; i < result.Rows(); ++i)
            {
                if (col.Length())
                {
                    col.Begin();
                    for (int j = 0; j < col.Length(); ++j)
                    {
                        col.Get(temp);
                        result.Get(i, j) = temp;
                    }
                    col.End();
                    if (i != (result.Rows() - 1))
                    {
                        row.Get(col);
                    }
                }

            }
            row.End();
            a = result;
        }
        else
        {
            row.End();
        }
    }
    else
    {
        a = cow2DArray<Value>(0, 0);
    }

}

template <class Value>
void omuGet(omuPrimTuple& args, cow2DArray<Value>& a)
{
    omuPrimTuple row(0, '(');
    omuPrimTuple col(0, '(');
    args.Get(row);

    if (row.Length())
    {
        row.Begin();
        row.Get(col);
        if (col.Length())
        {
            cow2DArray<Value> result(row.Length(), col.Length());
            Value temp;
            for (int i = 0; i < result.Rows(); ++i)
            {
                col.Begin();
                for (int j = 0; j < result.Cols(); ++j)
                {
                    col.Get(temp);
                    result.Get(i, j) = temp;
                }
                col.End();
                if (i != (result.Rows() - 1))
                {
                    row.Get(col);
                }
            }
            row.End();
            a = result;
        }
        else
        {
            row.End();
        }
    }
    else
    {
        a = cow2DArray<Value>(0, 0);
    }
}

template <class Arg>
void omuGetIrregular(omuArguments& args, cow2DArray<Arg>& a, const QString& name)
{
    omuPrimTuple values;
    args.Get(values, name);
    if (args.ErrorOnPrevious())
        return;

    omuArguments newArgs(1);
    newArgs.Put(values);
    newArgs.Begin();
    omuGetIrregular<Arg>(newArgs, a);
    newArgs.End();
}

template <class Arg>
void omuGet(omuPrimTuple& args, cowList<Arg>& a)
{
    omuPrimTuple values;
    args.Get(values);
    if (!args.Alternative())
    {
        a.Clear();
        values.Begin();
        Arg val;
        for (int i = 0; i < values.Length(); ++i)
        {
            values.Get(val);
            a.Append(val);
        }

        values.End();
    }
}

template <class Arg>
void omuGet(omuArguments& args, cowList<Arg>& a, const QString& name)
{
    omuPrimTuple values;
    args.Get(values, name);
    if (args.ErrorOnPrevious())
        return;

    omuArguments newArgs(1);
    newArgs.Put(values);
    newArgs.Begin();
    omuGet<Arg>(newArgs, a);
    newArgs.End();
}

#endif