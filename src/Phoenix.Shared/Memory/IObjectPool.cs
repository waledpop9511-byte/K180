namespace Phoenix.Shared.Memory
{
    public interface IObjectPool<T>
    {
        public T Take();
        public void Return(T obj);
    }
}
