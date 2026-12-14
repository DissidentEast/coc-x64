////////////////////////////////////////////////////////////////////////////
//	Module 		: object_cloner.h
//	Created 	: 13.07.2004
//  Modified 	: 13.07.2004
//	Author		: Dmitriy Iassenev
//	Description : Object cloner
////////////////////////////////////////////////////////////////////////////

#pragma once

struct CCloner {
	template <typename T>
	struct CHelper {
		template <bool a>
		IC	static void clone(const T &_src, T &_dst)
		{
			_dst				= _src;
		}

		template <>
		IC	static void clone<true>(const T &_src, T &_dst)
		{
			_dst				= xr_new<object_type_traits::remove_pointer<T>::type>(*_src);
			CCloner::clone	(*_src,*_dst);
		}
	};

	IC	static void clone(LPCSTR _src, LPCSTR &_dst)
	{
		_dst							= _src;
	}

	IC	static void clone(LPSTR  _src, LPSTR &_dst)
	{
		_dst							= xr_strdup(_src);
	}

	IC	static void clone(const shared_str &_src, shared_str &_dst)
	{
		_dst							= _src;
	}

	template <typename T1, typename T2>
	IC	static void clone(const std::pair<T1,T2> &_src, std::pair<T1,T2> &_dst)
	{
		clone(const_cast<object_type_traits::remove_const<T1>::type&>(_src.first),const_cast<object_type_traits::remove_const<T1>::type&>(_dst.first));
		clone(_src.second,_dst.second);
	}

	template <typename T, int size>
	IC	static void clone(const svector<T,size> &_src, svector<T,size> &_dst)
	{
		_dst.resize						(_src.size());
		svector<T,size>::iterator		J = _dst.begin();
		svector<T,size>::const_iterator	I = _src.begin(); 
		svector<T,size>::const_iterator	E = _src.end();
		for ( ; I != E; ++I, ++J)
			clone						(*I,*J);
	}

	template <typename T1, typename T2>
	IC	static void clone(const std::queue<T1,T2> &__1, std::queue<T1,T2> &__2)
	{
		std::queue<T1,T2>			_src = __1;
		std::queue<T1,T2>			_dst;
		
		for ( ; !_src.empty(); _src.pop())
			_dst.push					(_src.front());

		while (!__2.empty())
			__2.pop();

		for ( ; !_dst.empty(); _dst.pop()) {
			std::queue<T1,T2>::value_type	t;
			CCloner::clone			(_dst.front(),t);
			__2.push				(t);
		}
	}

	template <template <typename _src, typename _dst> class T1, typename T2, typename T3>
	IC	static void clone(const T1<T2,T3> &__1, T1<T2,T3> &__2, bool)
	{
		T1<T2,T3>					_src = __1;
		T1<T2,T3>					_dst;

		for ( ; !_src.empty(); _src.pop())
			_dst.push					(_src.top());

		while (!__2.empty())
			__2.pop();

		for ( ; !_dst.empty(); _dst.pop()) {
			T1<T2,T3>::value_type	t;
			CCloner::clone			(_dst.top(),t);
			__2.push				(t);
		}
	}

	template <template <typename _src, typename _dst, typename _3> class T1, typename T2, typename T3, typename T4>
	IC	static void clone(const T1<T2,T3,T4> &__1, T1<T2,T3,T4> &__2, bool)
	{
		T1<T2,T3,T4>				_src = __1;
		T1<T2,T3,T4>				_dst;

		for ( ; !_src.empty(); _src.pop())
			_dst.push					(_src.top());

		while (!__2.empty())
			__2.pop();

		for ( ; !_dst.empty(); _dst.pop()) {
			T1<T2,T3,T4>::value_type	t;
			CCloner::clone			(_dst.top(),t);
			__2.push				(t);
		}
	}

	template <typename T1, typename T2>
	IC	static void clone(const xr_stack<T1,T2> &_src, xr_stack<T1,T2> &_dst)
	{
		return					(clone(_src,_dst,true));
	}

	template <typename T1, typename T2, typename T3>
	IC	static void clone(const std::priority_queue<T1,T2,T3> &_src, std::priority_queue<T1,T2,T3> &_dst)
	{
		return					(clone(_src,_dst,true));
	}

	struct CHelper3 {
		template <template <typename _src> class T1, typename T2>
		IC	static void add(T1<T2> &data, typename T1<T2>::value_type &value)
		{
			data.push_back		(value);
		}

		template <typename T1, typename T2>
		IC	static void add(T1 &data, typename T2 &value)
		{
			data.insert			(value);
		}

		template <typename T>
		IC	static void clone(const T &_src, T &_dst)
		{
			_dst.clear			();
			T::const_iterator	I = _src.begin();
			T::const_iterator	E = _src.end();
			for ( ; I != E; ++I) {
				T::value_type	t;
				CCloner::clone	(*I,t);
				add				(_dst,t);
			}
		}
	};

	template <typename T>
	struct CHelper4 {
		template <bool a>
		IC	static void clone(const T &_src, T &_dst)
		{
			CHelper<T>::clone<object_type_traits::is_pointer<T>::value>(_src,_dst);
		}

		template <>
		IC	static void clone<true>(const T &_src, T &_dst)
		{
			CHelper3::clone(_src,_dst);
		}
	};

	template <typename T>
	IC	static void clone(const T &_src, T &_dst)
	{
		CHelper4<T>::clone<object_type_traits::is_stl_container<T>::value>(_src,_dst);
	}
};

IC	void clone(LPCSTR p0, LPSTR &p1)
{
	p1				= xr_strdup(p0);
}

template <typename T>
IC	void clone(const T &p0, T &p1)
{
	CCloner::clone	(p0,p1);
}
